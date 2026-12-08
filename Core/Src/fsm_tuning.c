#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "hardware_config.h"
#include "traffic_light.h"
#include "fsm_mode.h"

void fsm_tuning_enter(void)
{
    app_draft = app_times;
    app_selected = 0U;
    app_invalid = 0U;
}

void fsm_tuning_run(void)
{
    /* Wait until the all-red transition has finished. */
    if (app_mode != MODE_TUNING || app_clearance) {
        return;
    }

    if (button_take_press(BTN_NEXT)) {
        app_selected = (app_selected + 1U) % 3U;
    }

    uint8_t increase = button_take_press(BTN_PLUS);
    uint8_t decrease = button_take_press(BTN_MINUS);
    uint8_t *duration;

    if (app_selected == 0U) {
        duration = &app_draft.red;
    } else if (app_selected == 1U) {
        duration = &app_draft.green;
    } else {
        duration = &app_draft.yellow;
    }

    if (increase && !decrease && *duration < HW_MAX_SECONDS) {
        (*duration)++;
    }
    if (decrease && !increase && *duration > HW_MIN_SECONDS) {
        (*duration)--;
    }
    if (increase || decrease) {
        app_invalid = 0U;
    }

    /* Selection order is red, green, yellow, not the LightColor order. */
    LightColor color;
    if (app_selected == 0U) {
        color = LIGHT_RED;
    } else if (app_selected == 1U) {
        color = LIGHT_GREEN;
    } else {
        color = LIGHT_YELLOW;
    }

    if (!traffic_tuning_preview(color)) {
        fsm_fault();
    }
}
