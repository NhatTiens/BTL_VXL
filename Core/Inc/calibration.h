#ifndef CALIBRATION_H
#define CALIBRATION_H
#include <stdint.h>
extern volatile uint8_t cal_road,cal_code,cal_done,cal_error;
void calibration_init(void);
uint8_t calibration_run(void);
#endif
