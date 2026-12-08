#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "fsm_mode.h"

static void start_phase(TrafficPhase phase)
{
    if (!traffic_apply_phase(phase)) {
        fsm_fault();
        return;
    }

    app_phase = phase;
    ++app_phase_changes;

    uint32_t duration;
    if (phase == PH_RED1_GREEN2 || phase == PH_GREEN1_RED2) {
        duration = app_times.green;
    } else {
        duration = app_times.yellow;
    }

    setTimer(TIMER_PHASE, duration * 100U);
}

void fsm_automatic_enter(void)
{
    start_phase(PH_RED1_GREEN2);
}

void fsm_automatic_run(void)
{
    if (!timer_flag[TIMER_PHASE]) {
        return;
    }

    TrafficPhase next_phase = (TrafficPhase)((app_phase + 1U) % 4U);
    start_phase(next_phase);
}
