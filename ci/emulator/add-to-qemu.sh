#!/bin/bash
# Add the MT8168 machine to a QEMU source tree.
set -euo pipefail
here=$(dirname "$(realpath "$0")"); cd "$1"
cp "$here/mt8168.c" hw/arm/mt8168.c
cat >> hw/arm/Kconfig <<'K'

config MT8168_TABLET
    bool
    default y
    depends on AARCH64
    depends on TCG
    select ARM_GIC
    select ARM_GICV5
    select SERIAL_MM
K
sed -i "/^arm_common_ss = ss.source_set()/a arm_common_ss.add(when: 'CONFIG_MT8168_TABLET', if_true: files('mt8168.c'))" hw/arm/meson.build
echo 'CONFIG_MT8168_TABLET=y' > configs/devices/aarch64-softmmu/mt8168.mak
