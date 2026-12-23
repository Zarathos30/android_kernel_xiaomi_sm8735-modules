/*
 * Copyright (C) 2010 - 2022 Novatek, Inc.
 *
 * $Revision: 103375 $
 * $Date: 2022-07-29 10:34:16 +0800 (週五, 29 七月 2022) $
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
#ifndef _LINUX_NVT_TOUCH_H
#define _LINUX_NVT_TOUCH_H

#include <linux/rtc.h>
#include <linux/time.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/input.h>
#include <linux/of.h>
#include <linux/spi/spi.h>
#include <linux/uaccess.h>
#include <linux/version.h>
#include <linux/debugfs.h>
#include <linux/pm_qos.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include "nt387xx_mem_map.h"

#define NVT_DRIVER_VERSION "nvt_version_2025.07.01-001"

#ifndef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#define CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#endif
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
#include "../xiaomi/xiaomi_touch.h"
#include <linux/power_supply.h>
#endif

#define TOUCH_EVENT_TRANSFER_ERR 912001001
#define TOUCH_EVENT_FWLOAD_ERR 912001002
#define TOUCH_EVENT_PARAM_ERR 912001003
#define TOUCH_EVENT_OPENTEST_FAIL 912002001
#define TOUCH_EVENT_SHORTTEST_FAIL 912002002
#define ERROR_DTS_PARSE 1
#define ERROR_REGULATOR_INIT 2
#define ERROR_GPIO_REQUEST 3

#define VALUE_TYPE_SIZE 6

#define NVT_DEBUG 0

/* SPI Pinctrl setup */
#define PINCTRL_STATE_ACTIVE "pmx_ts_active"
#define PINCTRL_STATE_SUSPEND "pmx_ts_suspend"
/* SPI Pinctrl setup end */

//---GPIO number---
#define NVTTOUCH_RST_PIN 980
#define NVTTOUCH_INT_PIN 943

//---INT trigger mode---
//#define IRQ_TYPE_EDGE_RISING 1
//#define IRQ_TYPE_EDGE_FALLING 2
#define INT_TRIGGER_TYPE IRQ_TYPE_EDGE_RISING

//---bus transfer length---
#define BUS_TRANSFER_LENGTH 256

//---SPI driver info.---
#define NVT_SPI_NAME "NVT-ts"

#if NVT_DEBUG
#define NVT_LOG(fmt, args...)                                                 \
	do {                                                                  \
		struct rtc_time tm;                                           \
		struct timespec64 tv;                                         \
		unsigned long local_time;                                     \
		ktime_get_real_ts64(&tv);                                     \
		local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60)); \
		rtc_time64_to_tm(local_time, &tm);                            \
		pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, \
		       tm.tm_min, tm.tm_sec, tv.tv_nsec / 1000000,            \
		       NVT_SPI_NAME, __func__, __LINE__, ##args);             \
	} while (0)
#else
#define NVT_LOG(fmt, args...)                                                 \
	do {                                                                  \
		struct rtc_time tm;                                           \
		struct timespec64 tv;                                         \
		unsigned long local_time;                                     \
		ktime_get_real_ts64(&tv);                                     \
		local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60)); \
		rtc_time64_to_tm(local_time, &tm);                            \
		pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, \
		       tm.tm_min, tm.tm_sec, tv.tv_nsec / 1000000,            \
		       NVT_SPI_NAME, __func__, __LINE__, ##args);             \
	} while (0)
#endif
#define NVT_ERR(fmt, args...)                                                 \
	do {                                                                  \
		struct rtc_time tm;                                           \
		struct timespec64 tv;                                         \
		unsigned long local_time;                                     \
		ktime_get_real_ts64(&tv);                                     \
		local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60)); \
		rtc_time64_to_tm(local_time, &tm);                            \
		pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, \
		       tm.tm_min, tm.tm_sec, tv.tv_nsec / 1000000,            \
		       NVT_SPI_NAME, __func__, __LINE__, ##args);             \
	} while (0)

//---Input device info.---
#define NVT_TS_NAME "NVTCapacitiveTouchScreen"

//---Touch info.---1280*2772
#define TOUCH_MAX_WIDTH 1280
#define TOUCH_MAX_HEIGHT 2772
#define TOUCH_RX_NUM 18
#define TOUCH_TX_NUM 39
#define TOUCH_MAX_FINGER_NUM 10
#define TOUCH_KEY_NUM 0
#define TOUCH_FOD_ID 9
#if TOUCH_KEY_NUM > 0
extern const uint16_t touch_key_array[TOUCH_KEY_NUM];
#endif
#define TOUCH_FORCE_NUM 1
#define SUPER_RESOLUTION_FACOTR 100

/* Enable only when module have tp reset pin and connected to host */
#define NVT_TOUCH_SUPPORT_HW_RST 0

//---Customerized func.---
#define NVT_TOUCH_PROC 1
#define NVT_TOUCH_EXT_PROC 1
#define NVT_TOUCH_MP 1
#define NVT_SAVE_TEST_DATA_IN_FILE 0
#define MT_PROTOCOL_B 1
#define WAKEUP_GESTURE 1

#define BOOT_UPDATE_FIRMWARE 1
#define BOOT_UPDATE_FIRMWARE_NAME "novatek_ts_fw.bin"
#define BOOT_UPDATE_FIRMWARE_NAME_CSOT "o10u/novatek_nt38771_o10u_fw_csot.bin"
#define BOOT_UPDATE_FIRMWARE_NAME_TM "o10u/novatek_nt38771_o10u_fw_tm.bin"
#define MP_UPDATE_FIRMWARE_NAME "novatek_ts_mp.bin"
#define MP_UPDATE_FIRMWARE_NAME_CSOT "o10u/novatek_nt38771_o10u_mp_csot.bin"
#define MP_UPDATE_FIRMWARE_NAME_TM "o10u/novatek_nt38771_o10u_mp_tm.bin"
#define BOOT_UPDATE_CONFIG_NAME_CSOT "o10u_nova_csot_thp_config.ini"
#define BOOT_UPDATE_CONFIG_NAME_TM "o10u_nova_tm_thp_config.ini"

#define TOUCH_ID 0

#define POINT_DATA_CHECKSUM 1
#define POINT_DATA_CHECKSUM_LEN 65

//---ESD Protect.---
#define NVT_TOUCH_ESD_PROTECT 0
#define NVT_TOUCH_ESD_CHECK_PERIOD 1500 /* ms */
#define NVT_TOUCH_WDT_RECOVERY 1

#if BOOT_UPDATE_FIRMWARE
#define SIZE_4KB 4096
#define FLASH_SECTOR_SIZE SIZE_4KB
#define FW_BIN_VER_OFFSET (fw_need_write_size - SIZE_4KB)
#define FW_BIN_VER_BAR_OFFSET (FW_BIN_VER_OFFSET + 1)
#define NVT_FLASH_END_FLAG_LEN 3
#define NVT_FLASH_END_FLAG_ADDR (fw_need_write_size - NVT_FLASH_END_FLAG_LEN)
#endif

#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
enum nvt_ic_state {
	NVT_IC_SUSPEND_IN,
	NVT_IC_SUSPEND_OUT,
	NVT_IC_RESUME_IN,
	NVT_IC_RESUME_OUT,
	NVT_IC_INIT,
};

#define GESTURE_CMD_DOUBLE_TAP 0x01
#define GESTURE_CMD_SINGLE_TAP 0x02
#define GESTURE_CMD_FOD 0x04

#endif /* CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE */

/*
 * struct ts_rawdata_info
 *
 */
#define TS_RAWDATA_BUFF_MAX 7000
#define TS_RAWDATA_RESULT_MAX 100
struct ts_rawdata_info {
	int used_size; /*fill in rawdata size*/
	s16 buff[TS_RAWDATA_BUFF_MAX];
	char result[TS_RAWDATA_RESULT_MAX];
};
#ifdef TOUCH_THP_SUPPORT
struct tp_frame {
	int64_t time_ns;
	uint64_t frame_cnt;
	int fod_pressed;
	int fod_trackingId;
	char tp_raw[5176];
};
#endif /*TOUCH_THP_SUPPORT*/
#define EVENTBUF_DEBUG_LEN 256

struct nvt_ts_data {
	struct spi_device *client;
	struct input_dev *input_dev;
	struct delayed_work nvt_fwu_work;
	uint16_t addr;
	int8_t phys[32];
	uint8_t fw_ver;
	uint8_t fw_type;
	uint8_t x_num;
	uint8_t y_num;
	uint8_t max_touch_num;
	uint8_t max_button_num;
	uint32_t int_trigger_type;
#ifdef CONFIG_TOUCHSCREEN_XIAOMI_TOUCHFEATURE
	/* lockdown */
	bool lkdown_readed;
	u8 lockdown_info[8];
	/* lockdown end */
	struct pm_qos_request pm_qos_req_irq;
	/* power supply */
	struct workqueue_struct *event_wq;
	struct work_struct power_supply_work;
	struct notifier_block power_supply_notifier;
	int is_usb_exist;
	/* power supply end*/
	/* Mmi tp selftest */
	int result_type;
	/* Mmi tp selftest end */
	/* gamemode setup */
	bool gamemode_enable;
	bool game_in_whitelist;
	bool game_in_whitelist_bak;
	u32 gamemode_config[3][5];
	/* gamemode setup end */
	struct device *dev;
	/* gesture mode setup */
	int ic_state;
	int gesture_command;
	int gesture_command_delayed;
	bool dev_pm_suspend;
	struct completion dev_pm_resume_completion;
	/* gesture mode setup end */
	/* resume use work queue setup */
	struct work_struct resume_work;
	/* resume use work queue setup end */
	/* SPI Pinctrl set up */
	struct pinctrl *ts_pinctrl;
	struct pinctrl_state *pinctrl_state_active;
	struct pinctrl_state *pinctrl_state_suspend;
	/* SPI Pinctrl setup end */
#endif
#ifdef CONFIG_TOUCHSCREEN_NVT_DEBUG_FS
	struct dentry *debugfs;
	uint8_t debug_flag;
	bool fw_debug;
#endif
	int32_t lcd_id_gpio;
	int32_t lcd_id_gpio2;
	int32_t lcd_id_value;
	int32_t irq_gpio;
	int32_t reset_gpio;
	struct mutex lock;
	const struct nvt_ts_mem_map *mmap;
	uint8_t hw_crc;
	uint8_t auto_copy;
	uint8_t bld_multi_header;
	bool use_gcm;
	uint16_t query_config_ver;
	uint16_t nvt_pid;
	uint8_t *rbuf;
	uint8_t *xbuf;
	struct mutex xbuf_lock;
	bool irq_enabled;
	bool is_cascade;
	uint8_t x_gang_num;
	uint8_t y_gang_num;
	uint32_t chip_ver_trim_addr;
	uint32_t swrst_sif_addr;
	uint32_t bld_spe_pups_addr;
	bool display_suspend_ready;
	bool fod_finger;
	int fod_setting;
	int nonui_status;
#ifdef CONFIG_MTK_SPI
	struct mt_chip_conf spi_ctrl;
#endif
#ifdef CONFIG_SPI_MT65XX
	struct mtk_chip_config spi_ctrl;
#endif
#ifdef TOUCH_THP_SUPPORT
	/* Xiaomi Host Touch Computing */
	uint16_t frame_len; // max frame length in bytes from polling info
	uint8_t *data_buf;
	struct tp_frame thp_frame;
	bool xm_htc_sw_reset; // software reset is on going
	bool xm_htc_report_coordinate;
	int16_t report_rate;
	uint8_t *eventbuf_debug;
#endif /*TOUCH_THP_SUPPORT*/
	bool enable_touch_raw;
	bool xm_htc_polled;
	bool ts_probe_start;
	bool ts_selftest_process;
	bool ts_selftest_process_cmd;
	bool doze_test;
	bool nvt_tool_in_use;
};

#if NVT_TOUCH_PROC
struct nvt_flash_data {
	rwlock_t lock;
};
#endif

enum THP_IC_MODE__COMMADN_TYPE {
	IC_MODE_0_TYPE = 0x01,
	IC_MODE_1_TYPE = 0x02,
	IC_MODE_2_TYPE = 0x04,
	IC_MODE_3_TYPE = 0x05,
	IC_MODE_4_TYPE = 0x06,
	IC_MODE_5_TYPE = 0x07,
	IC_MODE_6_TYPE = 0x08,
	IC_MODE_7_TYPE = 0x09,
	IC_MODE_8_TYPE = 0x0A,
	IC_MODE_9_TYPE = 0x0C,
	IC_MODE_10_TYPE = 0x0D,
	IC_MODE_11_TYPE = 0x0E,
	IC_MODE_12_TYPE = 0x0F,
	IC_MODE_13_TYPE = 0x10,
	IC_MODE_14_TYPE = 0x11,
	IC_MODE_15_TYPE = 0x12,
	IC_MODE_16_TYPE = 0x13,
	IC_MODE_17_TYPE = 0x14,
	IC_MODE_18_TYPE = 0x15,
	IC_MODE_19_TYPE = 0x16,
	IC_MODE_20_TYPE = 0x17,
	IC_MODE_21_TYPE = 0x18,
	IC_MODE_22_TYPE = 0x19,
	IC_MODE_23_TYPE = 0x1A,
	IC_MODE_24_TYPE = 0x1B,
	IC_MODE_25_TYPE = 0x1C,
	IC_MODE_26_TYPE = 0x1D,
	IC_MODE_27_TYPE = 0x1E,
	IC_MODE_28_TYPE = 0x1F,
	IC_MODE_29_TYPE = 0x23,
	IC_MODE_30_TYPE = 0x24,
	IC_MODE_31_TYPE = 0x25,
	IC_MODE_32_TYPE = 0x26,
	IC_MODE_33_TYPE = 0x27,
};

typedef enum {
	RESET_STATE_INIT = 0xA0, // IC reset
	RESET_STATE_REK, // ReK baseline
	RESET_STATE_REK_FINISH, // baseline is ready
	RESET_STATE_NORMAL_RUN, // normal run
	RESET_STATE_MAX = 0xAF
} RST_COMPLETE_STATE;

typedef enum {
	EVENT_MAP_HOST_CMD = 0x50,
	EVENT_MAP_HANDSHAKING_or_SUB_CMD_BYTE = 0x51,
	EVENT_MAP_RESET_COMPLETE = 0x60,
	EVENT_MAP_FWINFO = 0x78,
	EVENT_MAP_PROJECTID = 0x9A,
} SPI_EVENT_MAP;

//---SPI READ/WRITE---
#define SPI_WRITE_MASK(a) (a | 0x80)
#define SPI_READ_MASK(a) (a & 0x7F)

#define DUMMY_BYTES (1)
#define NVT_TRANSFER_LEN (15 * 1024)
#define NVT_READ_LEN (8 * 1024) // change 2 to 8 len
#define NVT_XBUF_LEN (NVT_TRANSFER_LEN + 1 + DUMMY_BYTES)
#ifdef TOUCH_THP_SUPPORT
#define DATA_BUF_LEN (8 * 1024)
#define XM_HTC_DEFAULT_FRAME_LEN (DATA_BUF_LEN - 256 - 1 - DUMMY_BYTES)
#endif /* #if TOUCH_THP_SUPPORT */

typedef enum { NVTWRITE = 0, NVTREAD = 1 } NVT_SPI_RW;

//---extern structures---
extern struct nvt_ts_data *ts;

//---extern functions---
int32_t CTP_SPI_READ(struct spi_device *client, uint8_t *buf, uint16_t len);
int32_t CTP_SPI_WRITE(struct spi_device *client, uint8_t *buf, uint16_t len);
void nvt_bootloader_reset(void);
void nvt_eng_reset(void);
void nvt_sw_reset(void);
void nvt_sw_reset_idle(void);
void nvt_boot_ready(void);
void nvt_fw_crc_enable(void);
void nvt_tx_auto_copy_mode(void);
void nvt_read_fw_history(uint32_t fw_history_addr);
void nvt_read_fw_history_all(void);
void nvt_read_print_fw_flow_debug_message(void);
int32_t nvt_update_firmware(char *firmware_name);
int32_t nvt_check_fw_reset_state(RST_COMPLETE_STATE check_reset_state);
int32_t nvt_get_fw_info(void);
int32_t nvt_clear_fw_status(void);
int32_t nvt_check_fw_status(void);
int32_t nvt_set_page(uint32_t addr);
int32_t nvt_wait_auto_copy(void);
int32_t nvt_write_addr(uint32_t addr, uint8_t data);
int32_t nvt_read_reg(nvt_ts_reg_t reg, uint8_t *val);
int32_t nvt_write_reg(nvt_ts_reg_t reg, uint8_t val);
int32_t nvt_set_extend_custom_cmd(uint8_t sub_cmd, int16_t value);
int32_t nvt_get_extend_custom_cmd(uint8_t sub_cmd, int16_t *value);
int32_t nvt_xm_htc_set_op_mode(int16_t op_mode);
int32_t nvt_xm_htc_set_report_rate(int16_t report_rate);
int32_t nvt_xm_htc_set_gesture_switch(int16_t gesture_switch);
int32_t nvt_xm_htc_set_fod_enable(int16_t fod_enable);
int32_t nvt_xm_htc_set_nonui_tp_on_off(int16_t nonui_tp_on_off);
int32_t nvt_xm_htc_set_idle_baseline_update(void);
int32_t nvt_xm_htc_set_idle_high_base_en(int16_t idle_high_base_en);
int32_t nvt_get_xm_htc_poll_info(void);
void nvt_fw_reload_recovery(void);
int nvt_ic_self_test_short(void);
int nvt_ic_self_test_open(void);
int32_t nvt_mp_proc_init(void);
void nvt_mp_proc_deinit(void);
ssize_t mi_dsi_panel_lockdown_info_read(unsigned char *plockdowninfo);
void dsi_panel_gesture_enable(bool enable);

#endif /* _LINUX_NVT_TOUCH_H */
