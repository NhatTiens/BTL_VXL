#ifndef BUTTON_H
#define BUTTON_H
#include <stdint.h>
#define BUTTON_COUNT 5U
#define BTN_MODE 0U
#define BTN_NEXT 1U
#define BTN_PLUS 2U
#define BTN_MINUS 3U
#define BTN_BACK 4U
extern volatile uint8_t btn_ready,btn_raw[BUTTON_COUNT],btn_idle[BUTTON_COUNT],btn_pressed[BUTTON_COUNT];
extern volatile uint32_t btn_press_count[BUTTON_COUNT];
void button_init(void);
void button_reading(void);
uint8_t button_take_press(uint8_t i);
uint8_t button_take_long(uint8_t i);
uint8_t button_down(uint8_t i);
void button_flush(void);
#endif
