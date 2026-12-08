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

void fsm_fault(void)
{
    ++app_faults;
    app_mode = MODE_FAULT;
    app_clearance = 0;

    stopTimer(TIMER_PHASE);
    stopTimer(TIMER_CLEARANCE);
    traffic_all_red();
    button_flush();
}

static void change_mode(AppMode next_mode)
{
    stopTimer(TIMER_PHASE);
    stopTimer(TIMER_CLEARANCE);
    stopTimer(TIMER_UI);
    button_flush();

    if (!traffic_all_red()) {
        fsm_fault();
        return;
    }

    app_mode = next_mode;
    ++app_mode_changes;
    app_clearance = 1;
    app_invalid = 0;
    setTimer(TIMER_CLEARANCE, HW_CLEARANCE_TICKS);

    if (next_mode == MODE_TUNING) {
        fsm_tuning_enter();
    }
}

void fsm_mode_init(void)
{
    global_init();
    software_timer_init();
    traffic_init();
    button_init();
    calibration_init();

    if (HW_USE_SAVED_MAP && traffic_enable()) {
        change_mode(MODE_AUTOMATIC);
    }
}

static void run_clearance(void)
{
    button_flush();
    if (!timer_flag[TIMER_CLEARANCE]) {
        return;
    }

    stopTimer(TIMER_CLEARANCE);
    app_clearance = 0;

    if (app_mode == MODE_AUTOMATIC) {
        fsm_automatic_enter();
    } else if (app_mode == MODE_MANUAL) {
        fsm_manual_enter();
    }
}

static void handle_mode_press(void)
{
    if (app_mode == MODE_AUTOMATIC) {
        change_mode(MODE_MANUAL);
    } else if (app_mode == MODE_MANUAL) {
        change_mode(MODE_TUNING);
    } else if (app_mode == MODE_TUNING) {
        if (!times_valid(app_draft)) {
            app_invalid = 1;
            return;
        }

        app_times = app_draft;
        change_mode(MODE_AUTOMATIC);
    }
}

void fsm_mode_run(void)
{
    if (app_mode == MODE_CALIBRATION) {
        if (calibration_run()) {
            change_mode(MODE_AUTOMATIC);
        }
        return;
    }

    if (app_mode == MODE_FAULT) {
        return;
    }

    if (app_clearance) {
        run_clearance();
        return;
    }

    if (button_take_press(BTN_BACK)) {
        app_draft = app_times;
        change_mode(MODE_AUTOMATIC);
        return;
    }

    if (button_take_press(BTN_MODE)) {
        handle_mode_press();
        return;
    }

    switch (app_mode) {
    case MODE_AUTOMATIC:
        fsm_automatic_run();
        break;
    case MODE_MANUAL:
        fsm_manual_run();
        break;
    case MODE_TUNING:
        fsm_tuning_run();
        break;
    default:
        fsm_fault();
        break;
    }

    /* Do not carry unused button events into the next mode. */
    button_flush();
}
