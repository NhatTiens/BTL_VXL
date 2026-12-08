#include "fsm_manual.h"
#include "fsm_mode.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"
#include "software_timer.h"

static void start_phase(TrafficPhase phase)
{
    if (!traffic_apply_phase(phase)) {
        fsm_fault();
        return;
    }

    app_phase = phase;
    ++app_phase_changes;

    /* Green can be held manually; yellow must finish its set time. */
    switch (phase) {
    case PH_RED1_YELLOW2:
    case PH_YELLOW1_RED2:
        setTimer(TIMER_PHASE, 100U * app_times.yellow);
        break;
    default:
        stopTimer(TIMER_PHASE);
        break;
    }
}

void fsm_manual_enter(void)
{
    start_phase(PH_RED1_GREEN2);
}

void fsm_manual_run(void)
{
    if (!button_take_press(BTN_NEXT)) {
        return;
    }

    if (app_phase != PH_RED1_GREEN2 &&
        app_phase != PH_GREEN1_RED2 &&
        !timer_flag[TIMER_PHASE]) {
        return;
    }

    TrafficPhase next_phase = (TrafficPhase)((app_phase + 1U) % 4U);
    start_phase(next_phase);
}
