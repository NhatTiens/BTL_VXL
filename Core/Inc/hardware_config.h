#ifndef HARDWARE_CONFIG_H
#define HARDWARE_CONFIG_H
/* Measured by user on both modules: 00 off, 01 yellow, 10 green, 11 red.
 * Override to 0 for calibration or host calibration regression tests. */
#ifndef HW_USE_SAVED_MAP
#define HW_USE_SAVED_MAP 1
#endif
#define HW_R1_RED 3U
#define HW_R1_YELLOW 1U
#define HW_R1_GREEN 2U
#define HW_R2_RED 3U
#define HW_R2_YELLOW 1U
#define HW_R2_GREEN 2U
/* 1: both modules preview selected colour, bench TUNING ONLY.
 * 0: road 1 previews; road 2 remains red. */
#ifndef HW_TUNING_DUAL_PREVIEW
#define HW_TUNING_DUAL_PREVIEW 1
#endif
#define HW_LCD_ADDR 0x21U
#define HW_DHT_ADDR 0x38U
/* LCD mapping used in the alpha driver, display confirmed by user. */
#define HW_LCD_RS 0x01U
#define HW_LCD_E  0x04U
#define HW_LCD_BL 0x08U
#define HW_LCD_D4 0x10U
#define HW_LCD_D5 0x20U
#define HW_LCD_D6 0x40U
#define HW_LCD_D7 0x80U
#define HW_LCD_BACKLIGHT_ON 0x08U
#define HW_I2C_TIMEOUT_MS 5U
#define HW_TICK_MS 10U
#define HW_CLEARANCE_TICKS 50U
#define HW_MIN_SECONDS 1U
#define HW_MAX_SECONDS 99U
#endif
