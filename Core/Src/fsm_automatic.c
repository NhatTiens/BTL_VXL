#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "fsm_mode.h"
static void phase_start(TrafficPhase p){
    if(!traffic_apply_phase(p)){fsm_fault();return;}
    app_phase=p;++app_phase_changes;
    setTimer(TIMER_PHASE,100U*((p==PH_RED1_GREEN2||p==PH_GREEN1_RED2)?app_times.green:app_times.yellow));
}
void fsm_automatic_enter(void){phase_start(PH_RED1_GREEN2);}
void fsm_automatic_run(void){if(timer_flag[TIMER_PHASE])phase_start((TrafficPhase)((app_phase+1U)%4U));}
