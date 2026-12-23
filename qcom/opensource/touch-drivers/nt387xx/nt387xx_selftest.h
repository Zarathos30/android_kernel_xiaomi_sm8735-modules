/*
 * Copyright (C) 2025 Novatek, Inc.
 *
 * $Revision: 71850 $
 * $Date: 2020-11-10 14:36:43 +0800 (週二, 10 十一月 2020) $
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 */
#define X_Y_MAX 64
#define X_Y_DIMENSION_MAX (X_Y_MAX * X_Y_MAX)
#define nvt_mp_printf(fmt, args...)              \
	do {                                     \
		if (!nvt_mp_test_result_printed) \
			printk(fmt, ##args);     \
	} while (0)
static int32_t PS_Config_Lmt_Short_TXRX_P[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_Short_TXRX_N[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_Short_TXTX_P[X_Y_MAX];

static int32_t PS_Config_Lmt_Short_TXTX_N[X_Y_MAX];

static int32_t PS_Config_Lmt_Short_RXRX_P[X_Y_MAX];

static int32_t PS_Config_Lmt_Short_RXRX_N[X_Y_MAX];

static int32_t PS_Config_Lmt_Open_Mutual_P[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_Open_Mutual_N[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_Open_SelfTX_P[X_Y_MAX];

static int32_t PS_Config_Lmt_Open_SelfTX_N[X_Y_MAX];

static int32_t PS_Config_Lmt_Open_SelfRX_P[X_Y_MAX];

static int32_t PS_Config_Lmt_Open_SelfRX_N[X_Y_MAX];

static int32_t PS_Config_Lmt_FW_Rawdata_P[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_FW_Rawdata_N[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_FW_CC_P[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_FW_CC_N[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_FW_Diff_P[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_FW_Diff_N[X_Y_DIMENSION_MAX];
static int32_t PS_Config_Lmt_FW_Digital_Diff_P[X_Y_DIMENSION_MAX];

static int32_t PS_Config_Lmt_FW_Digital_Diff_N[X_Y_DIMENSION_MAX];
static int32_t PS_Config_Lmt_FlatnessValueOper1_P[4];

static int32_t PS_Config_Lmt_FlatnessValueOper1_N[4];
static int32_t PS_Config_Diff_Test_Frame = 50;
static int32_t PS_Config_Digital_Diff_Test_Frame = 50;
