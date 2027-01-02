/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * f732_sat_jd9365_inx_wxga_ips_8: no public source exists. Rebuilt from the code and data of the
 * stock Onn Surf 8 Gen 2 kernel.
 */

#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/gpio.h>

#include "lcm_drv.h"

#define FRAME_WIDTH		800
#define FRAME_HEIGHT		1280

#define REGFLAG_DELAY		0xFE
#define REGFLAG_END_OF_TABLE	0xFF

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
	{0x11, 1, {0x00} },
	{REGFLAG_DELAY, 200, {} },
	{0xE0, 1, {0x00} },
	{0xE1, 1, {0x93} },
	{0xE2, 1, {0x65} },
	{0xE3, 1, {0xF8} },
	{0xE0, 1, {0x01} },
	{0x37, 1, {0x09} },
	{0xE0, 1, {0x00} },
	{REGFLAG_DELAY, 10, {} },
	{0x29, 1, {0x00} },
	{REGFLAG_DELAY, 20, {} },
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
	params->dsi.mode = BURST_VDO_MODE;
	params->dsi.LANE_NUM = LCM_FOUR_LANE;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.vertical_sync_active = 4;
	params->dsi.vertical_backporch = 8;
	params->dsi.vertical_frontporch = 30;
	params->dsi.vertical_active_line = FRAME_HEIGHT;
	params->dsi.horizontal_sync_active = 20;
	params->dsi.horizontal_backporch = 20;
	params->dsi.horizontal_frontporch = 20;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;
	params->dsi.PLL_CLOCK = 210;
	params->dsi.noncont_clock = 1;
	params->dsi.noncont_clock_period = 2;
}

static void lcm_init(void)
{
	lcm_set_gpio_output(GPIO_LCM_PWR, 1);
	MDELAY(10);
	lcm_set_gpio_output(GPIO_LCM_VDD, 1);
	MDELAY(20);
	lcm_set_gpio_output(GPIO_LCM_RST, 1);
	MDELAY(50);
	lcm_set_gpio_output(GPIO_LCM_RST, 0);
	MDELAY(50);
	lcm_set_gpio_output(GPIO_LCM_RST, 1);
	MDELAY(20);

	push_table(lcm_initialization_setting, ARRAY_SIZE(lcm_initialization_setting), 1);
	MDELAY(50);
}

static void lcm_suspend(void)
{
	unsigned int data_array[16];

	data_array[0] = 0x00280500;
	dsi_set_cmdq(data_array, 1, 1);
	MDELAY(30);
	data_array[0] = 0x00100500;
	dsi_set_cmdq(data_array, 1, 1);
	MDELAY(120);

	lcm_set_gpio_output(GPIO_LCM_RST, 0);
	MDELAY(10);
	lcm_set_gpio_output(GPIO_LCM_PWR, 0);
	MDELAY(10);
	lcm_set_gpio_output(GPIO_LCM_VDD, 0);
	MDELAY(80);
}

static void lcm_resume(void)
{
	lcm_init();
}

struct LCM_DRIVER f732_sat_jd9365_inx_wxga_ips_8_lcm_drv = {
	.name = "f732_sat_jd9365_inx_wxga_ips_8",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
};
