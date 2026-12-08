#include "fsm_manual.h"
#include "fsm_mode.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"
#include "software_timer.h"
static void phase_start(TrafficPhase p){
    if(!traffic_apply_phase(p)){fsm_fault();return;}
    app_phase=p;++app_phase_changes;
    /* Manual green may be held; yellow cannot be shortened below its configured time. */
    if(p==PH_RED1_YELLOW2||p==PH_YELLOW1_RED2)setTimer(TIMER_PHASE,100U*app_times.yellow);
    else stopTimer(TIMER_PHASE);
}
void fsm_manual_enter(void){phase_start(PH_RED1_GREEN2);}
void fsm_manual_run(void){
    uint8_t next=button_take_press(BTN_NEXT);
    if(next&&((app_phase==PH_RED1_GREEN2||app_phase==PH_GREEN1_RED2)||timer_flag[TIMER_PHASE]))
        phase_start((TrafficPhase)((app_phase+1U)%4U));
}
