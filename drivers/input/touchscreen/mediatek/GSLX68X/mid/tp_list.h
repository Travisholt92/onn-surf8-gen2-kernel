#ifndef _GSL_TP_LIST_H_
#define _GSL_TP_LIST_H_

#include <linux/kernel.h>
#include "gslx680_config.h"
#include "TEST_COMPATIBILITY.h"

/*
 * The stock kernel has twelve projects here: C854, RC15F2, C102, C86G,
 * C805G, C732, C710, S805E, S808, S117N, S737 and S101E. It always selects
 * "C732_DFL_WXGA_8" (see tp_gsl_model_get), so only C732 is kept.
 */
#include "C732_DFL_WXGA_8.h"
#include "C732_DFL_WXGA_101.h"
#include "C732_DFL_WSVGA_7.h"

static int tpd_keys_local[3] = {KEY_MENU, KEY_HOMEPAGE, KEY_BACK};
static int tpd_keys_local_home[1] = {KEY_HOMEPAGE};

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

static ALL_TP_INFO gsl_tp_info[] = {
	{
		.name = "C732",
		.tp_gsl_modle = 5,
		.pro_tp_data = C732_project_data,
		.HAVE_KEY = 0,
		.tp_num = ARRAY_SIZE(C732_project_data),
		.gpio_led_pin = 0,
	},
};

#endif
