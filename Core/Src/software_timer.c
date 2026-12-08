#include "software_timer.h"
#include "scheduler.h"

static uint32_t expiry_tick[SOFT_TIMER_COUNT];
static uint8_t running[SOFT_TIMER_COUNT];
volatile uint8_t timer_flag[SOFT_TIMER_COUNT];

void software_timer_init(void)
{
    for (uint8_t id = 0; id < SOFT_TIMER_COUNT; ++id) {
        stopTimer(id);
    }
}

void setTimer(uint8_t id, uint32_t ticks)
{
    if (id >= SOFT_TIMER_COUNT) {
        return;
    }

    if (ticks > 0x7fffffffU) {
        ticks = 0x7fffffffU;
    }

    expiry_tick[id] = SCH_GetTick() + ticks;
    running[id] = (ticks != 0U);
    timer_flag[id] = (ticks == 0U);
}

void stopTimer(uint8_t id)
{
    if (id >= SOFT_TIMER_COUNT) {
        return;
    }

    running[id] = 0;
    timer_flag[id] = 0;
    expiry_tick[id] = 0;
}

uint32_t timer_remaining(uint8_t id)
{
    if (id >= SOFT_TIMER_COUNT || !running[id]) {
        return 0;
    }

    uint32_t remaining = expiry_tick[id] - SCH_GetTick();
    if (remaining > 0x7fffffffU) {
        return 0;
    }
    return remaining;
}

void software_timer_run(void)
{
    uint32_t now = SCH_GetTick();

    for (uint8_t id = 0; id < SOFT_TIMER_COUNT; ++id) {
        if (!running[id]) {
            continue;
        }
        if ((now - expiry_tick[id]) >= 0x80000000U) {
            continue;
        }

        running[id] = 0;
        timer_flag[id] = 1;
    }
}
