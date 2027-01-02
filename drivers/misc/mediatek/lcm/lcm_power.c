// SPDX-License-Identifier: GPL-2.0
#include "mt65xx_lcm_list.h"
#include <lcm_drv.h>

#if !defined(BUILD_LK) && defined(F732_GX_OTM1287A_AUO_WXGANL_IPS_101)
/*
 * Power supply and pins of the f732 panels. No public source exists, this is
 * rebuilt from the stock Onn Surf 8 Gen 2 kernel. Stock requests the VDD pin
 * again for the two LED pins, that is kept.
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>

struct regulator *lcm_vgp;
unsigned int GPIO_LCM_PWR;
unsigned int GPIO_LCM_RST;
unsigned int GPIO_LCM_VDD;
unsigned int GPIO_LED_R_EN;
unsigned int GPIO_LED_G_EN;
unsigned int GPIO_LED_MIC33V_EN;

int lcm_get_vgp_supply(struct device *dev)
{
	int ret;
	struct regulator *lcm_vgp_ldo;

	printk("LCM: lcm_get_vgp_supply is going\n");

	lcm_vgp_ldo = devm_regulator_get(dev, "reg-lcm");
	if (IS_ERR(lcm_vgp_ldo)) {
		ret = PTR_ERR(lcm_vgp_ldo);
		printk("failed to get reg-lcm LDO, %d\n", ret);
		return ret;
	}

	printk("LCM: lcm get supply ok.\n");

	ret = regulator_enable(lcm_vgp_ldo);
	/* get current voltage settings */
	ret = regulator_get_voltage(lcm_vgp_ldo);
	printk("lcm LDO voltage = %d in LK stage\n", ret);

	lcm_vgp = lcm_vgp_ldo;
	if (!lcm_vgp)
		printk("==========lxl(failed lcm_vgp)============\n");

	return ret;
}

int lcm_vgp_supply_enable(void)
{
	int ret;
	unsigned int volt;

	if (lcm_vgp == NULL)
		return 0;

	ret = regulator_set_voltage(lcm_vgp, 1800000, 1800000);
	if (ret != 0)
		return ret;

	volt = regulator_get_voltage(lcm_vgp);
	if (volt == 1800000)
		pr_notice("LCM: check voltage=1800000 pass!\n");

	ret = regulator_enable(lcm_vgp);

	return ret;
}
EXPORT_SYMBOL_GPL(lcm_vgp_supply_enable);

int lcm_vgp_supply_disable(void)
{
	int ret = 0;
	unsigned int isenable;

	if (lcm_vgp == NULL)
		return 0;

	isenable = regulator_is_enabled(lcm_vgp);
	printk("LCM: query regulator enable status[%d]\n", isenable);

	if (isenable) {
		ret = regulator_disable(lcm_vgp);
		if (ret != 0)
			return ret;
		isenable = regulator_is_enabled(lcm_vgp);
	}

	return ret;
}
EXPORT_SYMBOL_GPL(lcm_vgp_supply_disable);

static void lcm_request_gpio_control(struct device *dev)
{
	GPIO_LCM_PWR = of_get_named_gpio(dev->of_node, "gpio_lcd_pwr", 0);
	gpio_request(GPIO_LCM_PWR, "GPIO_LCD_PWR");
	GPIO_LCM_RST = of_get_named_gpio(dev->of_node, "gpio_lcd_rst", 0);
	gpio_request(GPIO_LCM_RST, "GPIO_LCM_RST");
	GPIO_LCM_VDD = of_get_named_gpio(dev->of_node, "gpio_lcd_vdd", 0);
	gpio_request(GPIO_LCM_VDD, "GPIO_LCM_VDD");
	GPIO_LED_R_EN = of_get_named_gpio(dev->of_node, "gpio_led_r_en", 0);
	gpio_request(GPIO_LCM_VDD, "GPIO_LED_R_EN");
	GPIO_LED_G_EN = of_get_named_gpio(dev->of_node, "gpio_led_g_en", 0);
	gpio_request(GPIO_LCM_VDD, "GPIO_LED_G_EN");
	GPIO_LED_MIC33V_EN = of_get_named_gpio(dev->of_node, "gpio_led_mic33v_en", 0);
	gpio_request(GPIO_LED_MIC33V_EN, "GPIO_LED_MIC33V_EN");
	printk("====(lcm_request_gpio_control  GPIO_LCM_PWR=%d )========\n",
	       GPIO_LCM_PWR);
	printk("====(lcm_request_gpio_control  GPIO_LCM_RST=%d )========\n",
	       GPIO_LCM_RST);
	printk("====(lcm_request_gpio_control  GPIO_LCM_VDD=%d )========\n",
	       GPIO_LCM_VDD);
	printk("====(lcm_request_gpio_control  GPIO_LED_R_EN=%d )========\n",
	       GPIO_LED_R_EN);
	printk("====(lcm_request_gpio_control  GPIO_LED_G_EN=%d )========\n",
	       GPIO_LED_G_EN);
}

static int lcm_driver_probe(struct device *dev, void const *data)
{
	printk("LCM: lcm_driver_probe\n");
	lcm_get_vgp_supply(dev);
	lcm_request_gpio_control(dev);

	return 0;
}

static const struct of_device_id lcm_platform_of_match[] = {
	{
		.compatible = "kd,mid-lcm",
		.data = 0,
	}, {
		/* sentinel */
	}
};

static int lcm_platform_probe(struct platform_device *pdev)
{
	const struct of_device_id *id;

	printk("===== mid-lcm (lcm_platform_probe)=====\n");

	id = of_match_node(lcm_platform_of_match, pdev->dev.of_node);
	if (!id)
		return -ENODEV;

	return lcm_driver_probe(&pdev->dev, id->data);
}

static struct platform_driver lcm_driver = {
	.probe = lcm_platform_probe,
	.driver = {
		.name = "mid-lcm",
		.owner = THIS_MODULE,
		.of_match_table = lcm_platform_of_match,
	},
};

static int __init lcm_init(void)
{
	if (platform_driver_register(&lcm_driver)) {
		printk("LCM: failed to register this driver!\n");
		return -ENODEV;
	}

	return 0;
}
static void __exit lcm_exit(void)
{
	platform_driver_unregister(&lcm_driver);
}
late_initcall(lcm_init);
module_exit(lcm_exit);
#endif
