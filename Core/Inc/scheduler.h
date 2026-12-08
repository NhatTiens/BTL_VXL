#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <stdint.h>
#define SCH_MAX_TASKS 16U
#define SCH_INVALID_ID 0U
#define SCH_OK 1U
#define SCH_ERROR 0U
/* Delay and Period are in TIM2 ticks (10 ms in this project). */
typedef struct {
    void (*pTask)(void);
    uint32_t Delay;  /* relative to preceding deadline, or queue base */
    uint32_t Period;
    uint8_t RunMe;
    uint32_t TaskID;
} sTask;
void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Update(void); /* TIM2 ISR only; O(1) */
void SCH_Dispatch_Tasks(void); /* foreground only; at most one ready task per call */
uint32_t SCH_GetTick(void);
uint8_t SCH_GetTaskCount(void);
#endif
