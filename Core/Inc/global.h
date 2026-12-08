#ifndef GLOBAL_H
#define GLOBAL_H
#include <stdint.h>
typedef enum { MODE_CALIBRATION, MODE_AUTOMATIC, MODE_MANUAL, MODE_TUNING, MODE_FAULT } AppMode;
typedef enum { PH_RED1_GREEN2, PH_RED1_YELLOW2, PH_GREEN1_RED2, PH_YELLOW1_RED2 } TrafficPhase;
typedef struct { uint8_t red, green, yellow; } TrafficTimes;
extern volatile AppMode app_mode;
extern volatile TrafficPhase app_phase;
extern volatile uint8_t app_clearance, app_selected, app_invalid;
extern TrafficTimes app_times, app_draft;
extern volatile uint32_t app_mode_changes, app_phase_changes, app_faults;
uint8_t times_valid(TrafficTimes t);
void global_init(void);
#endif
