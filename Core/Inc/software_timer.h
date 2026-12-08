#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H
#include <stdint.h>
#define SOFT_TIMER_COUNT 4U
#define TIMER_PHASE 0U
#define TIMER_CLEARANCE 1U
#define TIMER_UI 2U
extern volatile uint8_t timer_flag[SOFT_TIMER_COUNT];
void software_timer_init(void);
void setTimer(uint8_t id,uint32_t ticks);
void stopTimer(uint8_t id);
uint32_t timer_remaining(uint8_t id);
void software_timer_run(void);
#endif
