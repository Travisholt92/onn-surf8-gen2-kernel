/*
 * Minimal MediaTek MT8168 machine for boot tests of tablet kernels.
 *
 * Real models: 4x Cortex-A53, GICv3, architected timer, PSCI over SMC, UART0.
 * Everything else below 0x40000000 is a register file that returns what was
 * written, changed by a text file with rules. It is enough to run the kernel
 * and its drivers' probe code. It is not a model of display, eMMC or radios.
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "qemu/osdep.h"
#include "qemu/units.h"
#include "qemu/error-report.h"
#include "qapi/error.h"
#include "qobject/qlist.h"
#include "system/address-spaces.h"
#include "system/system.h"
#include "system/reset.h"
#include "hw/arm/bsa.h"
#include "hw/char/serial-mm.h"
#include "hw/core/boards.h"
#include "hw/core/loader.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/sysbus.h"
#include "hw/core/irq.h"
#include "hw/intc/arm_gicv3_common.h"
#include "target/arm/cpu.h"
#include "target/arm/cpu-qom.h"

#define TYPE_MT8168_MACHINE MACHINE_TYPE_NAME("mt8168")
OBJECT_DECLARE_SIMPLE_TYPE(Mt8168State, MT8168_MACHINE)

#define IO_SIZE    0x40000000ULL
#define RAM_BASE   0x40000000ULL
#define KERNEL_AT  0x40080000ULL
#define DTB_AT     0x54000000ULL
#define INITRD_AT  0x55000000ULL
#define GICD_AT    0x0c000000ULL
#define GICR_AT    0x0c080000ULL
#define UART0_AT   0x11002000ULL
#define UART0_SPI  35
#define NUM_SPI    352
#define NUM_CPU    4

typedef enum { R_RO, R_OR, R_ANDN, R_MIRROR, R_BIT, R_COUNT, R_SET, R_CLR, R_W1C } RuleType;
typedef struct Rule {
    RuleType type;
    uint32_t a, b, c;
    struct Rule *next;
} Rule;

struct Mt8168State {
    MachineState parent_obj;
    ARMCPU *cpu[NUM_CPU];
    MemoryRegion io;
    GHashTable *pages;              /* page number -> uint32_t[1024] */
    GHashTable *rules;              /* register -> Rule list */
    GHashTable *seen;               /* (register << 1 | write) -> count */
    char *rules_path, *log_path;
    FILE *log;
    uint32_t wrap_base, pmic[0x8000], pmic_rdata, pmic_fsm;
    struct { uint32_t dst, src; } pbits[256];       /* PMIC status field <- control field */
    int npbits;
    uint32_t ram[16][2];            /* words that the bootloader leaves in RAM */
    int nram;
};

static uint32_t *reg(Mt8168State *s, uint32_t addr)
{
    uint32_t *p = g_hash_table_lookup(s->pages, GUINT_TO_POINTER(addr >> 12));

    if (!p) {
        p = g_new0(uint32_t, 1024);
        g_hash_table_insert(s->pages, GUINT_TO_POINTER(addr >> 12), p);
    }
    return &p[(addr & 0xfff) >> 2];
}

static void note(Mt8168State *s, uint32_t addr, bool write, uint32_t val)
{
    gpointer key = GUINT_TO_POINTER(addr | write);
    guint n;

    if (!s->log) {
        return;
    }
    n = GPOINTER_TO_UINT(g_hash_table_lookup(s->seen, key)) + 1;
    g_hash_table_insert(s->seen, key, GUINT_TO_POINTER(n));
    if (n <= 2 || n == 1000 || n == 100000 || n == 10000000) {
        fprintf(s->log, "%.6f %c %08x %08x #%u\n",
                qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) / 1e9,
                write ? 'W' : 'R', addr, val, n);
        fflush(s->log);
    }
}

static uint32_t reg_read(Mt8168State *s, uint32_t addr)
{
    uint32_t val = *reg(s, addr);
    Rule *r;

    if (s->wrap_base && addr == s->wrap_base + 4) {     /* WACS2_RDATA */
        return s->pmic_rdata | s->pmic_fsm << 16 | 3u << 20;
    }
    for (r = g_hash_table_lookup(s->rules, GUINT_TO_POINTER(addr)); r; r = r->next) {
        switch (r->type) {
        case R_RO:     val = r->b; break;
        case R_OR:     val |= r->b; break;
        case R_ANDN:   val &= ~r->b; break;
        case R_MIRROR: val = *reg(s, r->b); break;
        case R_BIT:    /* bit b.low of this register follows bit b.high of register c */
            val = deposit32(val, r->b & 31, 1, extract32(*reg(s, r->c), r->b >> 8 & 31, 1));
            break;
        case R_COUNT:  val = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) / 1000 * r->b; break;
        default: break;
        }
    }
    return val;
}

static void reg_write(Mt8168State *s, uint32_t addr, uint32_t val)
{
    Rule *r;

    if (s->wrap_base && addr == s->wrap_base) {         /* WACS2_CMD */
        uint32_t idx = extract32(val, 16, 15);

        if (val >> 31) {
            s->pmic[idx] = val & 0xffff;
            s->pmic_fsm = 0;
        } else {
            s->pmic_rdata = s->pmic[idx];
            for (int i = 0; i < s->npbits; i++) {
                uint32_t d = s->pbits[i].dst, c = s->pbits[i].src;

                if ((d & 0xffff) >> 1 == idx) {
                    s->pmic_rdata = deposit32(s->pmic_rdata, d >> 16 & 15, d >> 24,
                        extract32(s->pmic[(c & 0xffff) >> 1], c >> 16 & 15, d >> 24));
                }
            }
            s->pmic_fsm = 6;                            /* waits for VLDCLR */
        }
        if (s->log) {
            fprintf(s->log, "PMIC %c %04x %04x\n", val >> 31 ? 'W' : 'R',
                    idx << 1, val >> 31 ? val & 0xffff : s->pmic_rdata);
        }
        return;
    }
    if (s->wrap_base && addr == s->wrap_base + 8) {     /* WACS2_VLDCLR */
        s->pmic_fsm = 0;
        return;
    }
    for (r = g_hash_table_lookup(s->rules, GUINT_TO_POINTER(addr)); r; r = r->next) {
        switch (r->type) {
        case R_SET: *reg(s, r->b) |= val; return;
        case R_CLR: *reg(s, r->b) &= ~val; return;
        case R_W1C: *reg(s, addr) &= ~val; return;
        default: break;
        }
    }
    *reg(s, addr) = val;
}

static uint64_t io_read(void *opaque, hwaddr addr, unsigned size)
{
    Mt8168State *s = opaque;
    uint32_t val = reg_read(s, addr & ~3);

    note(s, addr & ~3, false, val);
    return extract32(val, (addr & 3) * 8, size * 8);
}

static void io_write(void *opaque, hwaddr addr, uint64_t data, unsigned size)
{
    Mt8168State *s = opaque;
    uint32_t val = data;

    if (size < 4) {
        val = deposit32(*reg(s, addr & ~3), (addr & 3) * 8, size * 8, data);
    }
    note(s, addr & ~3, true, val);
    reg_write(s, addr & ~3, val);
}

static const MemoryRegionOps io_ops = {
    .read = io_read,
    .write = io_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid = { .min_access_size = 1, .max_access_size = 8, .unaligned = false },
    .impl = { .min_access_size = 1, .max_access_size = 4 },
};

static void add_rule(Mt8168State *s, RuleType type, uint32_t a, uint32_t b, uint32_t c)
{
    Rule *r = g_new0(Rule, 1), *last;

    *r = (Rule) { .type = type, .a = a, .b = b, .c = c };
    last = g_hash_table_lookup(s->rules, GUINT_TO_POINTER(a));
    if (!last) {
        g_hash_table_insert(s->rules, GUINT_TO_POINTER(a), r);
        return;
    }
    while (last->next) {
        last = last->next;
    }
    last->next = r;
}

static void load_rules(Mt8168State *s)
{
    g_autofree char *text = NULL;
    g_auto(GStrv) lines = NULL;

    if (!s->rules_path) {
        return;
    }
    if (!g_file_get_contents(s->rules_path, &text, NULL, NULL)) {
        error_report("cannot read rules %s", s->rules_path);
        exit(1);
    }
    lines = g_strsplit(text, "\n", -1);
    for (int i = 0; lines[i]; i++) {
        static const struct { const char *name; RuleType type; } names[] = {
            { "ro", R_RO }, { "or", R_OR }, { "andn", R_ANDN }, { "mirror", R_MIRROR },
            { "bit", R_BIT }, { "count", R_COUNT }, { "set", R_SET }, { "clr", R_CLR },
            { "w1c", R_W1C },
        };
        char name[16] = "";
        char *comment = strchr(lines[i], '#');
        unsigned a = 0, b = 0, c = 0;
        int j, n;

        if (comment) {
            *comment = 0;
        }
        n = sscanf(lines[i], "%15s %x %x %x", name, &a, &b, &c);
        if (n < 2) {
            continue;
        }
        if (!strcmp(name, "init")) {
            *reg(s, a) = b;
        } else if (!strcmp(name, "pwrap")) {
            s->wrap_base = a;
        } else if (!strcmp(name, "pbits")) {      /* pbits width:shift:reg shift:reg */
            if (s->npbits == ARRAY_SIZE(s->pbits) || !(a >> 24) || (a >> 24) > 16) {
                error_report("%s:%d: bad pbits rule", s->rules_path, i + 1);
                exit(1);
            }
            s->pbits[s->npbits].dst = a;
            s->pbits[s->npbits++].src = b;
        } else if (!strcmp(name, "ram") && s->nram < ARRAY_SIZE(s->ram)) {
            s->ram[s->nram][0] = a;
            s->ram[s->nram++][1] = b;
        } else if (!strcmp(name, "pmic")) {
            s->pmic[a >> 1 & 0x7fff] = b;
        } else {
            for (j = 0; j < ARRAY_SIZE(names) && strcmp(name, names[j].name); j++) {
            }
            if (j == ARRAY_SIZE(names)) {
                error_report("%s:%d: unknown rule '%s'", s->rules_path, i + 1, name);
                exit(1);
            }
            add_rule(s, names[j].type, a, b, c);
        }
    }
}

static void mt8168_reset(void *opaque)
{
    Mt8168State *s = opaque;

    for (int i = 0; i < NUM_CPU; i++) {
        cpu_reset(CPU(s->cpu[i]));
    }
    cpu_set_pc(CPU(s->cpu[0]), RAM_BASE);
    for (int i = 0; i < s->nram; i++) {
        uint32_t le = cpu_to_le32(s->ram[i][1]);

        address_space_write(&address_space_memory, s->ram[i][0], MEMTXATTRS_UNSPECIFIED, &le, 4);
    }
}

static DeviceState *create_gic(Mt8168State *s)
{
    DeviceState *gic = qdev_new(gicv3_class_name());
    SysBusDevice *sbd = SYS_BUS_DEVICE(gic);
    QList *regions = qlist_new();

    qdev_prop_set_uint32(gic, "revision", 3);
    qdev_prop_set_uint32(gic, "num-cpu", NUM_CPU);
    qdev_prop_set_uint32(gic, "num-irq", NUM_SPI + GIC_INTERNAL);
    qlist_append_int(regions, NUM_CPU);
    qdev_prop_set_array(gic, "redist-region-count", regions);
    object_property_set_link(OBJECT(gic), "sysmem", OBJECT(get_system_memory()), &error_fatal);
    sysbus_realize_and_unref(sbd, &error_fatal);
    sysbus_mmio_map(sbd, 0, GICD_AT);
    sysbus_mmio_map(sbd, 1, GICR_AT);

    for (int i = 0; i < NUM_CPU; i++) {
        DeviceState *cpu = DEVICE(s->cpu[i]);
        int ppi = NUM_SPI + i * GIC_INTERNAL;

        qdev_connect_gpio_out(cpu, GTIMER_PHYS, qdev_get_gpio_in(gic, ppi + ARCH_TIMER_NS_EL1_IRQ));
        qdev_connect_gpio_out(cpu, GTIMER_VIRT, qdev_get_gpio_in(gic, ppi + ARCH_TIMER_VIRT_IRQ));
        qdev_connect_gpio_out(cpu, GTIMER_HYP, qdev_get_gpio_in(gic, ppi + ARCH_TIMER_NS_EL2_IRQ));
        qdev_connect_gpio_out(cpu, GTIMER_SEC, qdev_get_gpio_in(gic, ppi + ARCH_TIMER_S_EL1_IRQ));
        sysbus_connect_irq(sbd, i, qdev_get_gpio_in(cpu, ARM_CPU_IRQ));
        sysbus_connect_irq(sbd, i + NUM_CPU, qdev_get_gpio_in(cpu, ARM_CPU_FIQ));
    }
    return gic;
}

static void mt8168_init(MachineState *machine)
{
    Mt8168State *s = MT8168_MACHINE(machine);
    MemoryRegion *mem = get_system_memory();
    DeviceState *gic;
    /* x0 = device tree, x1-x3 = 0, jump to the kernel: what the bootloader does */
    static const uint32_t stub[] = {
        0xd2aa8000,     /* mov x0, #0x54000000 */
        0xd2800001, 0xd2800002, 0xd2800003,
        0xd2a80004,     /* mov x4, #0x40000000 */
        0x91420084,     /* add x4, x4, #0x80, lsl #12 */
        0xd61f0080,     /* br x4 */
    };

    if (machine->smp.cpus != NUM_CPU || machine->ram_size != 2 * GiB) {
        error_report("the tablet has 4 CPUs and 2 GiB RAM");
        exit(1);
    }
    if (!machine->kernel_filename || !machine->dtb) {
        error_report("-kernel (uncompressed Image) and -dtb are needed");
        exit(1);
    }
    s->pages = g_hash_table_new(NULL, NULL);
    s->rules = g_hash_table_new(NULL, NULL);
    s->seen = g_hash_table_new(NULL, NULL);
    if (s->log_path) {
        s->log = fopen(s->log_path, "w");
    }
    load_rules(s);

    for (int i = 0; i < NUM_CPU; i++) {
        Object *cpu = object_new(machine->cpu_type);

        s->cpu[i] = ARM_CPU(cpu);
        object_property_set_bool(cpu, "has_el3", false, &error_fatal);
        object_property_set_bool(cpu, "has_el2", false, &error_fatal);
        object_property_set_int(cpu, "psci-conduit", QEMU_PSCI_CONDUIT_SMC, &error_fatal);
        object_property_set_int(cpu, "cntfrq", 13000000, &error_fatal);
        object_property_set_bool(cpu, "start-powered-off", i > 0, &error_fatal);
        qdev_realize(DEVICE(cpu), NULL, &error_fatal);
    }

    memory_region_init_io(&s->io, OBJECT(s), &io_ops, s, "mt8168.io", IO_SIZE);
    memory_region_add_subregion_overlap(mem, 0, &s->io, -1000);
    memory_region_add_subregion(mem, RAM_BASE, machine->ram);
    gic = create_gic(s);
    serial_mm_init(mem, UART0_AT, 2, qdev_get_gpio_in(gic, UART0_SPI), 1625000,
                   serial_hd(0), DEVICE_LITTLE_ENDIAN);

    rom_add_blob_fixed("mt8168.stub", stub, sizeof(stub), RAM_BASE);
    load_image_targphys(machine->kernel_filename, KERNEL_AT, DTB_AT - KERNEL_AT, &error_fatal);
    load_image_targphys(machine->dtb, DTB_AT, 2 * MiB, &error_fatal);
    if (machine->initrd_filename) {
        load_image_targphys(machine->initrd_filename, INITRD_AT, 64 * MiB, &error_fatal);
    }
    qemu_register_reset(mt8168_reset, s);
}

static char *get_rules(Object *o, Error **errp) { return g_strdup(MT8168_MACHINE(o)->rules_path); }
static void set_rules(Object *o, const char *v, Error **errp) { MT8168_MACHINE(o)->rules_path = g_strdup(v); }
static char *get_log(Object *o, Error **errp) { return g_strdup(MT8168_MACHINE(o)->log_path); }
static void set_log(Object *o, const char *v, Error **errp) { MT8168_MACHINE(o)->log_path = g_strdup(v); }

static void mt8168_class_init(ObjectClass *oc, const void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    mc->desc = "MediaTek MT8168 tablet, boot test only";
    mc->init = mt8168_init;
    mc->default_cpus = mc->min_cpus = mc->max_cpus = NUM_CPU;
    mc->default_cpu_type = ARM_CPU_TYPE_NAME("cortex-a53");
    mc->default_ram_id = "mt8168.ram";
    mc->default_ram_size = 2 * GiB;
    object_class_property_add_str(oc, "rules", get_rules, set_rules);
    object_class_property_add_str(oc, "mmio-log", get_log, set_log);
}

static const TypeInfo mt8168_types[] = {
    {
        .name = TYPE_MT8168_MACHINE,
        .parent = TYPE_MACHINE,
        .class_init = mt8168_class_init,
        .instance_size = sizeof(Mt8168State),
    },
};
DEFINE_TYPES(mt8168_types)
