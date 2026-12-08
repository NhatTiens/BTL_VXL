#ifndef BOARD_IO_H
#define BOARD_IO_H
#include <stdint.h>
uint8_t board_button_raw(uint8_t index);
void board_traffic_raw(uint8_t a, uint8_t b); /* both modules in ONE GPIO BSRR write */
void board_led(uint8_t index, uint8_t on);
uint8_t board_i2c_write(uint8_t addr, const uint8_t *data, uint16_t size);
uint8_t board_i2c_read(uint8_t addr, uint8_t *data, uint16_t size);
#endif
