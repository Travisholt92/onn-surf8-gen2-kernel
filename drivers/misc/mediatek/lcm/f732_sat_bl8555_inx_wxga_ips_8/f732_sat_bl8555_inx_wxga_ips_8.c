/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * f732_sat_bl8555_inx_wxga_ips_8: no public source exists. Rebuilt from the code and data of the
 * stock Onn Surf 8 Gen 2 kernel.
 */

#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/gpio.h>

#include "lcm_drv.h"

#define FRAME_WIDTH		800
#define FRAME_HEIGHT		1280

#define REGFLAG_DELAY		0xFF
#define REGFLAG_END_OF_TABLE	0xFE

extern unsigned int GPIO_LCM_PWR;
extern unsigned int GPIO_LCM_RST;
extern unsigned int GPIO_LCM_VDD;

static struct LCM_UTIL_FUNCS lcm_util;

#define MDELAY(n) (lcm_util.mdelay(n))
#define dsi_set_cmdq_V2(cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)
#define dsi_set_cmdq(pdata, queue_size, force_update) \
	lcm_util.dsi_set_cmdq(pdata, queue_size, force_update)

struct LCM_setting_table {
	unsigned int cmd;
	unsigned char count;
	unsigned char para_list[64];
};

static struct LCM_setting_table lcm_initialization_setting[] = {
	{0xEE, 1, {0x50} },
	{0xEA, 2, {0x85, 0x55} },
	{0x30, 1, {0x00} },
	{0x90, 2, {0xA0, 0x00} },
	{0x7A, 1, {0x20} },
	{0x7B, 1, {0x00} },
	{0x7D, 1, {0x00} },
	{0x99, 1, {0x00} },
	{0x97, 1, {0x09} },
	{0x24, 1, {0x20} },
	{0x95, 1, {0x74} },
	{0x56, 1, {0x03} },
	{0xEE, 1, {0x60} },
	{0x21, 1, {0x01} },
	{0x27, 1, {0x62} },
	{0x2C, 1, {0xF9} },
	{0x30, 1, {0x01} },
	{0x32, 1, {0xD9} },
	{0x34, 1, {0x3F} },
	{0x3B, 1, {0x00} },
	{0x3C, 1, {0x24} },
	{0x3D, 2, {0x03, 0xA4} },
	{0x44, 1, {0x0A} },
	{0x46, 1, {0x1F} },
	{0x42, 2, {0x6E, 0x6E} },
	{0x86, 1, {0x20} },
	{0x91, 1, {0x22} },
	{0x92, 1, {0x22} },
	{0x93, 1, {0x9F} },
	{0x9A, 1, {0x00} },
	{0x9B, 2, {0x02, 0x80} },
	{0x47, 5, {0x15, 0x2C, 0x3A, 0x42, 0x50} },
	{0x5A, 5, {0x15, 0x2C, 0x3A, 0x42, 0x50} },
	{0x4C, 5, {0x5D, 0x59, 0x6D, 0x51, 0x51} },
	{0x5F, 5, {0x5D, 0x59, 0x6D, 0x51, 0x51} },
	{0x51, 5, {0x52, 0x37, 0x4C, 0x46, 0x54} },
	{0x64, 5, {0x52, 0x37, 0x4C, 0x46, 0x54} },
	{0x56, 4, {0x57, 0x62, 0x6F, 0x7F} },
	{0x69, 4, {0x57, 0x62, 0x6F, 0x7F} },
	{0xEE, 1, {0x70} },
	{0x00, 4, {0x04, 0x08, 0x00, 0x01} },
	{0x04, 4, {0x04, 0x08, 0x55, 0x01} },
	{0x08, 4, {0x08, 0x0C, 0x55, 0x01} },
	{0x0C, 2, {0x45, 0x45} },
	{0x10, 5, {0x06, 0x0A, 0x00, 0x00, 0x00} },
	{0x15, 4, {0x00, 0x0F, 0x0D, 0x0C} },
	{0x20, 5, {0x0D, 0x12, 0x00, 0x00, 0x00} },
	{0x25, 4, {0x00, 0x0F, 0x0D, 0x0C} },
	{0x29, 2, {0x45, 0x45} },
	{0x45, 1, {0x01} },
	{0x46, 5, {0xFF, 0x00, 0x00, 0x00, 0x50} },
	{0x4B, 1, {0x88} },
	{0x30, 6, {0x12, 0x13, 0x55, 0x7D, 0x7D, 0x3C} },
	{0x36, 6, {0x12, 0x13, 0x55, 0x7D, 0x7D, 0x3C} },
	{0x60, 5, {0x04, 0x3C, 0x3C, 0x08, 0x60} },
	{0x65, 5, {0x20, 0x3C, 0x1A, 0x18, 0x3C} },
	{0x6A, 5, {0x16, 0x14, 0x3C, 0x12, 0x10} },
	{0x6F, 5, {0x00, 0x3C, 0x3C, 0x3C, 0x3C} },
	{0x74, 2, {0x3C, 0x3C} },
	{0x80, 5, {0x05, 0x3C, 0x3C, 0x09, 0x60} },
	{0x85, 5, {0x20, 0x3C, 0x1B, 0x19, 0x3C} },
	{0x8A, 5, {0x17, 0x15, 0x3C, 0x13, 0x11} },
	{0x8F, 5, {0x01, 0x3C, 0x3C, 0x3C, 0x3C} },
	{0x94, 2, {0x3C, 0x3C} },
	{0xEA, 2, {0x00, 0x00} },
	{0xEE, 1, {0x00} },
	{0x11, 1, {0x00} },
	{REGFLAG_DELAY, 120, {} },
	{0x29, 1, {0x00} },
	{REGFLAG_DELAY, 20, {} },
};

static struct LCM_setting_table lcm_suspend_setting[] = {
	{0x28, 1, {0x00} },
	{REGFLAG_DELAY, 60, {} },
	{0x10, 1, {0x00} },
	{REGFLAG_DELAY, 60, {} },
	{REGFLAG_END_OF_TABLE, 0, {} },
};

static void lcm_set_gpio_output(unsigned int GPIO, unsigned int output)
{
	gpio_direction_output(GPIO, output);
	gpio_set_value(GPIO, output);
}

static void push_table(struct LCM_setting_table *table, unsigned int count,
		       unsigned char force_update)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		unsigned int cmd = table[i].cmd;

		switch (cmd) {
		case REGFLAG_DELAY:
			MDELAY(table[i].count);
			break;
		case REGFLAG_END_OF_TABLE:
			break;
		default:
			dsi_set_cmdq_V2(cmd, table[i].count,
					table[i].para_list, force_update);
		}
	}
}

static void lcm_set_util_funcs(const struct LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(struct LCM_UTIL_FUNCS));
}

static void lcm_get_params(struct LCM_PARAMS *params)
{
	memset(params, 0, sizeof(struct LCM_PARAMS));
	params->type = LCM_TYPE_DSI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;
	params->dsi.mode = SYNC_EVENT_VDO_MODE;
	params->dsi.LANE_NUM = LCM_FOUR_LANE;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.vertical_sync_active = 4;
	params->dsi.vertical_backporch = 8;
	params->dsi.vertical_frontporch = 16;
	params->dsi.vertical_active_line = FRAME_HEIGHT;
	params->dsi.horizontal_sync_active = 20;
	params->dsi.horizontal_backporch = 20;
	params->dsi.horizontal_frontporch = 90;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;
	params->dsi.PLL_CLOCK = 220;
	params->dsi.ssc_disable = 1;
	params->dsi.cont_clock = 1;
	params->dsi.edp_panel = 1;
}

static void lcm_init(void)
{
	lcm_set_gpio_output(GPIO_LCM_PWR, 0);
	lcm_set_gpio_output(GPIO_LCM_VDD, 0);
	MDELAY(50);
	lcm_set_gpio_output(GPIO_LCM_PWR, 1);
	MDELAY(50);
	lcm_set_gpio_output(GPIO_LCM_VDD, 1);
	MDELAY(50);
	lcm_set_gpio_output(GPIO_LCM_RST, 1);
	MDELAY(60);
	lcm_set_gpio_output(GPIO_LCM_RST, 0);
	MDELAY(60);
	lcm_set_gpio_output(GPIO_LCM_RST, 1);
	MDELAY(60);

	push_table(lcm_initialization_setting, ARRAY_SIZE(lcm_initialization_setting), 1);
	MDELAY(20);
}

static void lcm_suspend(void)
{
	push_table(lcm_suspend_setting, ARRAY_SIZE(lcm_suspend_setting), 1);

	lcm_set_gpio_output(GPIO_LCM_RST, 0);
	MDELAY(10);
	lcm_set_gpio_output(GPIO_LCM_PWR, 0);
	MDELAY(10);
	lcm_set_gpio_output(GPIO_LCM_VDD, 0);
	MDELAY(200);
}

static void lcm_resume(void)
{
	lcm_init();
}

struct LCM_DRIVER f732_sat_bl8555_inx_wxga_ips_8_lcm_drv = {
	.name = "f732_sat_bl8555_inx_wxga_ips_8",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
};
