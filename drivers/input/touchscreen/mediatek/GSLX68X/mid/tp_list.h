#ifndef _GSL_TP_LIST_H_
#define _GSL_TP_LIST_H_

#include <linux/kernel.h>
#include "gslx680_config.h"
#include "TEST_COMPATIBILITY.h"

/*
 * The twelve projects of the stock kernel, in its order. The stock kernel
 * always selects "C732_DFL_WXGA_8" (see tp_gsl_model_get).
 */
#include "S808_RSS_WXGA_8.h"
#include "C854G_TP_MF595.h"
#include "C854G_TP_MF633.h"
#include "RC15F2_OLM.h"
#include "C102_DPT.h"
#include "C102_DPT_WUXGA.h"
#include "C86G_AG.h"
#include "C805G_DX.h"
#include "C805G_HK_WUXGA.h"
#include "C805G_HK_WXGA.h"
#include "C805G_WJ.h"
#include "C732_DFL_WXGA_101.h"
#include "C732_DFL_WXGA_8.h"
#include "C732_DFL_WSVGA_7.h"
#include "C710_gsl3676.h"
#include "C805G_DZ_WXGA.h"
#include "C805G_DZ_WUXGA.h"
#include "C805G_YJ_WUXGA.h"
#include "C805G_YJ_WXGA.h"
#include "C805G_HPL_WXGA.h"
#include "C805G_XC_WXGA_8.h"
#include "S805E_HK_WXGA_8.h"
#include "S805E_HW_WXGA_8.h"
#include "S805E_HK_WUXGA_8.h"
#include "S808_DFL_WUXGA_101.h"
#include "S808E_DZ_WXGA.h"
#include "S805E_NAND_HK_WXGA.h"
#include "S805E_JWN_WXGA_8.h"
#include "S805E_SL_WXGA_101.h"
#include "S117N_gsl3676.h"
#include "S737_GSL1680.h"
#include "S101E_AG.h"
#include "C805G_WUXGA.h"

static int tpd_keys_local[3] = {KEY_MENU, KEY_HOMEPAGE, KEY_BACK};
static int tpd_keys_local_home[1] = {KEY_HOMEPAGE};

static TP_PROJECT_DATA S101E_project_data[] = {
	{
		.name = "S101E_AG",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S101E_AG,
		.p_fw = GSLX680_FW_S101E_AG,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S101E_AG),
	},
};

static TP_PROJECT_DATA C854_project_data[] = {
	{
		.name = "C854G_TP_MF595",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C854G_TP_MF595,
		.p_fw = GSLX680_FW_C854G_TP_MF595,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C854G_TP_MF595),
	},
	{
		.name = "C854G_TP_MF633",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C854G_TP_MF633,
		.p_fw = GSLX680_FW_C854G_TP_MF633,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C854G_TP_MF633),
	},
};

static TP_PROJECT_DATA RC15F2_project_data[] = {
	{
		.name = "RC15F2_OLM",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_RC15F2_OLM,
		.p_fw = GSLX680_FW_RC15F2_OLM,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_RC15F2_OLM),
	},
};

static TP_PROJECT_DATA C102_project_data[] = {
	{
		.name = "C102_DPT",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C102_DPT,
		.p_fw = GSLX680_FW_C102_DPT,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C102_DPT),
	},
	{
		.name = "C102_DPT_WUXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C102_DPT_WUXGA,
		.p_fw = GSLX680_FW_C102_DPT_WUXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C102_DPT_WUXGA),
	},
};

static TP_PROJECT_DATA C86G_project_data[] = {
	{
		.name = "C86G_AG",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C86G_AG,
		.p_fw = GSLX680_FW_C86G_AG,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C86G_AG),
	},
};

static TP_PROJECT_DATA C805G_project_data[] = {
	{
		.name = "C805G_XC_WXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_XC_WXGA_8,
		.p_fw = GSLX680_FW_C805G_XC_WXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_XC_WXGA_8),
	},
	{
		.name = "C805G_YJ_WUXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_YJ_WUXGA,
		.p_fw = GSLX680_FW_C805G_YJ_WUXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_YJ_WUXGA),
	},
	{
		.name = "C805G_DX",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_DX,
		.p_fw = GSLX680_FW_C805G_DX,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_DX),
	},
	{
		.name = "C805G_HK_WUXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_HK_WUXGA,
		.p_fw = GSLX680_FW_C805G_HK_WUXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_HK_WUXGA),
	},
	{
		.name = "C805G_HK_WXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_HK_WXGA,
		.p_fw = GSLX680_FW_C805G_HK_WXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_HK_WXGA),
	},
	{
		.name = "C805G_WJ",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_WJ,
		.p_fw = GSLX680_FW_C805G_WJ,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_WJ),
	},
	{
		.name = "C805G_WUXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_WUXGA,
		.p_fw = GSLX680_FW_C805G_WUXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_WUXGA),
	},
	{
		.name = "C805G_DZ_WXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_DZ_WXGA,
		.p_fw = GSLX680_FW_C805G_DZ_WXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_DZ_WXGA),
	},
	{
		.name = "C805G_DZ_WUXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_DZ_WUXGA,
		.p_fw = GSLX680_FW_C805G_DZ_WUXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_DZ_WUXGA),
	},
	{
		.name = "C805G_YJ_WXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_YJ_WXGA,
		.p_fw = GSLX680_FW_C805G_YJ_WXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_YJ_WXGA),
	},
	{
		.name = "C805G_HPL_WXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C805G_HPL_WXGA,
		.p_fw = GSLX680_FW_C805G_HPL_WXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C805G_HPL_WXGA),
	},
};

static TP_PROJECT_DATA S805E_project_data[] = {
	{
		.name = "S805E_HK_WXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S805E_HK_WXGA_8,
		.p_fw = GSLX680_FW_S805E_HK_WXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S805E_HK_WXGA_8),
	},
	{
		.name = "S805E_HW_WXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S805E_HW_WXGA_8,
		.p_fw = GSLX680_FW_S805E_HW_WXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S805E_HW_WXGA_8),
	},
	{
		.name = "S805E_HK_WUXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S805E_HK_WUXGA_8,
		.p_fw = GSLX680_FW_S805E_HK_WUXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S805E_HK_WUXGA_8),
	},
	{
		.name = "S805E_NAND_HK_WXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S805E_NAND_HK_WXGA,
		.p_fw = GSLX680_FW_S805E_NAND_HK_WXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S805E_NAND_HK_WXGA),
	},
	{
		.name = "S805E_JWN_WXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S805E_JWN_WXGA_8,
		.p_fw = GSLX680_FW_S805E_JWN_WXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S805E_JWN_WXGA_8),
	},
	{
		.name = "S805E_SL_WXGA_101",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S805E_SL_WXGA_101,
		.p_fw = GSLX680_FW_S805E_SL_WXGA_101,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S805E_SL_WXGA_101),
	},
};

static TP_PROJECT_DATA S808_project_data[] = {
	{
		.name = "S808_DFL_WUXGA_101",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S808_DFL_WUXGA_101,
		.p_fw = GSLX680_FW_S808_DFL_WUXGA_101,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S808_DFL_WUXGA_101),
	},
	{
		.name = "S808E_DZ_WXGA",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S808E_DZ_WXGA,
		.p_fw = GSLX680_FW_S808E_DZ_WXGA,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S808E_DZ_WXGA),
	},
	{
		.name = "S808_RSS_WXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S808_RSS_WXGA_8,
		.p_fw = GSLX680_FW_S808_RSS_WXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S808_RSS_WXGA_8),
	},
};

static TP_PROJECT_DATA S737_project_data[] = {
	{
		.name = "S737_GSL1680",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S737_GSL1680,
		.p_fw = GSLX680_FW_S737_GSL1680,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S737_GSL1680),
	},
};

static TP_PROJECT_DATA C732_project_data[] = {
	{
		.name = "C732_DFL_WXGA_8",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C732_DFL_WXGA_8,
		.p_fw = GSLX680_FW_C732_DFL_WXGA_8,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C732_DFL_WXGA_8),
	},
	{
		.name = "C732_DFL_WXGA_101",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C732_DFL_WXGA_101,
		.p_fw = GSLX680_FW_C732_DFL_WXGA_101,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C732_DFL_WXGA_101),
	},
	{
		.name = "C732_DFL_WSVGA_7",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C732_DFL_WSVGA_7,
		.p_fw = GSLX680_FW_C732_DFL_WSVGA_7,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C732_DFL_WSVGA_7),
	},
};

static TP_PROJECT_DATA C710_project_data[] = {
	{
		.name = "C710_gsl3676",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_C710_gsl3676,
		.p_fw = GSLX680_FW_C710_gsl3676,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_C710_gsl3676),
	},
};

static TP_PROJECT_DATA S117N_project_data[] = {
	{
		.name = "S117N_gsl3676",
		.tp_id = {0xff, 0xff, 0xff, 0xff},
		.p_gsl_config_data_id = gsl_config_data_id_S117N_gsl3676,
		.p_fw = GSLX680_FW_S117N_gsl3676,
		.tp_source_len = ARRAY_SIZE(GSLX680_FW_S117N_gsl3676),
	},
};

static ALL_TP_INFO gsl_tp_info[] = {
	{
		.name = "C854",
		.tp_gsl_modle = 0,
		.pro_tp_data = C854_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C854_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "RC15F2",
		.tp_gsl_modle = 1,
		.pro_tp_data = RC15F2_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(RC15F2_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "C102",
		.tp_gsl_modle = 2,
		.pro_tp_data = C102_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C102_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "C86G",
		.tp_gsl_modle = 3,
		.pro_tp_data = C86G_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C86G_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "C805G",
		.tp_gsl_modle = 4,
		.pro_tp_data = C805G_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C805G_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "C732",
		.tp_gsl_modle = 5,
		.pro_tp_data = C732_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C732_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "C710",
		.tp_gsl_modle = 6,
		.pro_tp_data = C710_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C710_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "S805E",
		.tp_gsl_modle = 7,
		.pro_tp_data = S805E_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(S805E_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "S808",
		.tp_gsl_modle = 8,
		.pro_tp_data = S808_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(S808_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "S117N",
		.tp_gsl_modle = 9,
		.pro_tp_data = S117N_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(S117N_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "S737",
		.tp_gsl_modle = 10,
		.pro_tp_data = S737_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(S737_project_data),
		.gpio_led_pin = 0,
	},
	{
		.name = "S101E",
		.tp_gsl_modle = 11,
		.pro_tp_data = S101E_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(S101E_project_data),
		.gpio_led_pin = 0,
	},
};

#endif
