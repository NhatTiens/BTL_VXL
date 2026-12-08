#include "fsm_mode.h"
#include "global.h"
#include "hardware_config.h"
#include "button.h"
#include "traffic_light.h"
#include "calibration.h"
#include "software_timer.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
void fsm_fault(void){++app_faults;app_mode=MODE_FAULT;app_clearance=0;stopTimer(TIMER_PHASE);stopTimer(TIMER_CLEARANCE);traffic_all_red();button_flush();}
static void switch_mode(AppMode mode){
    stopTimer(TIMER_PHASE);stopTimer(TIMER_CLEARANCE);stopTimer(TIMER_UI);button_flush();
    if(!traffic_all_red()){fsm_fault();return;}
    app_mode=mode;++app_mode_changes;app_clearance=1;app_invalid=0;
    setTimer(TIMER_CLEARANCE,HW_CLEARANCE_TICKS);
    if(mode==MODE_TUNING)fsm_tuning_enter();
}
void fsm_mode_init(void){
    global_init();software_timer_init();traffic_init();button_init();calibration_init();
    if(HW_USE_SAVED_MAP&&traffic_enable())switch_mode(MODE_AUTOMATIC);
}
void fsm_mode_run(void){
    if(app_mode==MODE_CALIBRATION){if(calibration_run())switch_mode(MODE_AUTOMATIC);return;}
    if(app_mode==MODE_FAULT)return;
    if(app_clearance){
        button_flush();
        if(timer_flag[TIMER_CLEARANCE]){
            stopTimer(TIMER_CLEARANCE);app_clearance=0;
            if(app_mode==MODE_AUTOMATIC)fsm_automatic_enter();
            else if(app_mode==MODE_MANUAL)fsm_manual_enter();
        }
        return;
    }
    if(button_take_press(BTN_BACK)){app_draft=app_times;switch_mode(MODE_AUTOMATIC);return;}
    if(button_take_press(BTN_MODE)){
        if(app_mode==MODE_AUTOMATIC)switch_mode(MODE_MANUAL);
        else if(app_mode==MODE_MANUAL)switch_mode(MODE_TUNING);
        else if(app_mode==MODE_TUNING){
            if(times_valid(app_draft)){app_times=app_draft;switch_mode(MODE_AUTOMATIC);}
            else app_invalid=1;
        }
        return;
    }
    switch(app_mode){
        case MODE_AUTOMATIC:fsm_automatic_run();break;
        case MODE_MANUAL:fsm_manual_run();break;
        case MODE_TUNING:fsm_tuning_run();break;
        default:fsm_fault();break;
    }
    /* Events unused in the current mode must not leak to a future mode. */
    button_flush();
}
