#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H
#include <stdint.h>
#include "global.h"
typedef enum { LIGHT_RED, LIGHT_YELLOW, LIGHT_GREEN } LightColor;
extern volatile uint8_t traffic_map[2][3],traffic_ready,traffic_raw_code[2];
extern volatile uint32_t traffic_rejected;
void traffic_init(void);
uint8_t traffic_map_valid(uint8_t road);
uint8_t traffic_enable(void);
void traffic_calibration_raw(uint8_t a,uint8_t b);
uint8_t traffic_set_pair(LightColor a,LightColor b);
uint8_t traffic_all_red(void);
uint8_t traffic_tuning_preview(LightColor color);
uint8_t traffic_apply_phase(TrafficPhase p);
#endif
