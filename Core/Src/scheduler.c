#include "scheduler.h"
#include "stm32f1xx.h" /* CMSIS: PRIMASK and interrupt controls */
#include <stddef.h>

/* Only the TIM2 ISR changes now_tick. Foreground queue operations are atomic
 * with respect to the ISR. No user callback is executed with IRQs masked. */
static volatile uint64_t now_tick;
static uint64_t base_tick;
static sTask tasks[SCH_MAX_TASKS];
static uint8_t count;
static uint32_t last_id;

static uint32_t lock_irq(void)
{
    uint32_t key = __get_PRIMASK();
    __disable_irq();
    __DMB();
    return key;
}
static void unlock_irq(uint32_t key)
{
    __DMB();
    __set_PRIMASK(key);
}
static void refresh_head(void)
{
    if (count != 0U)
        tasks[0].RunMe = (now_tick - base_tick >= tasks[0].Delay) ? 1U : 0U;
}
/* Rebase when the head is not overdue; preserve pending deadlines otherwise. */
static void rebase(void)
{
    if (count == 0U) {
        base_tick = now_tick;
    } else {
        uint64_t elapsed = now_tick - base_tick;
        if (elapsed < tasks[0].Delay) {
            tasks[0].Delay -= (uint32_t)elapsed;
            base_tick = now_tick;
        }
    }
}
/* Caller holds lock. Stable FIFO for tasks with equal deadlines. */
static uint8_t insert_task(sTask task, uint32_t delay)
{
    uint8_t i = 0U, j;
    uint64_t offset;
    uint32_t remaining;
    if (count >= SCH_MAX_TASKS) return SCH_ERROR;
    rebase();
    offset = (now_tick - base_tick) + (uint64_t)delay;
    if (offset > UINT32_MAX) return SCH_ERROR;
    remaining = (uint32_t)offset;
    while (i < count && remaining >= tasks[i].Delay) {
        remaining -= tasks[i].Delay;
        ++i;
    }
    for (j = count; j > i; --j) tasks[j] = tasks[j-1U];
    task.Delay = remaining;
    task.RunMe = 0U;
    tasks[i] = task;
    ++count;
    if (i + 1U < count) tasks[i+1U].Delay -= remaining;
    refresh_head();
    return SCH_OK;
}
void SCH_Init(void)
{
    uint32_t key = lock_irq();
    now_tick = 0U;
    base_tick = 0U;
    count = 0U;
    last_id = 0U;
    for (uint8_t i = 0; i < SCH_MAX_TASKS; ++i) tasks[i] = (sTask){0};
    unlock_irq(key);
}
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD)
{
    uint32_t key, id = SCH_INVALID_ID;
    sTask task;
    if (pFunc == NULL) return id;
    key = lock_irq();
    if (last_id != UINT32_MAX) {
        task = (sTask){pFunc, 0U, PERIOD, 0U, last_id + 1U};
        if (insert_task(task, DELAY) == SCH_OK) id = ++last_id;
    }
    unlock_irq(key);
    return id;
}
uint8_t SCH_Delete_Task(uint32_t taskID)
{
    uint32_t key = lock_irq();
    uint8_t i, j;
    if (taskID != SCH_INVALID_ID) {
        for (i = 0; i < count; ++i) {
            if (tasks[i].TaskID == taskID) {
                /* Preserve absolute deadlines of every surviving task. */
                if (i + 1U < count) tasks[i+1U].Delay += tasks[i].Delay;
                for (j = i; j + 1U < count; ++j) tasks[j] = tasks[j+1U];
                tasks[--count] = (sTask){0};
                if (count == 0U) base_tick = now_tick;
                refresh_head();
                unlock_irq(key);
                return SCH_OK;
            }
        }
    }
    unlock_irq(key);
    return SCH_ERROR;
}
void SCH_Update(void)
{
    /* O(1): increment clock, examine only the head; never scan or run tasks.
     * Elapsed tick accounting continues even when head is already ready. */
    ++now_tick;
    refresh_head();
}
void SCH_Dispatch_Tasks(void)
{
    sTask task;
    uint32_t key = lock_irq();
    if (count == 0U || tasks[0].RunMe == 0U) {
        unlock_irq(key);
        return;
    }
    task = tasks[0];
    base_tick += task.Delay;
    for (uint8_t i = 0; i + 1U < count; ++i) tasks[i] = tasks[i+1U];
    tasks[--count] = (sTask){0};
    if (count == 0U) base_tick = now_tick;
    /* Periodic tasks requeue with same ID, delay relative to dispatch start.
     * Fixed-delay policy: no burst replay of missed releases. Requeue before
     * callback, so a periodic callback can delete itself by its ID. */
    if (task.Period != 0U) {
        if (insert_task(task, task.Period) != SCH_OK) {
            /* Only possible with an excessive outstanding time horizon. */
            refresh_head();
        }
    } else {
        refresh_head();
    }
    unlock_irq(key);
    task.pTask();
}
uint32_t SCH_GetTick(void)
{
    uint32_t key = lock_irq();
    uint32_t tick = (uint32_t)now_tick;
    unlock_irq(key);
    return tick;
}
uint8_t SCH_GetTaskCount(void)
{
    uint32_t key = lock_irq();
    uint8_t n = count;
    unlock_irq(key);
    return n;
}
