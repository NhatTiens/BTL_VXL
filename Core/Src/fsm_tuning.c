#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "hardware_config.h"
#include "traffic_light.h"
#include "fsm_mode.h"

/* Dedicated bench Tuning preview; normal traffic interlock stays intact. */
void fsm_tuning_enter(void)
{
    app_draft = app_times;
    app_selected = 0U;
    app_invalid = 0U;
}

void fsm_tuning_run(void)
{
    /* The mode manager holds all-red during the transition. */
    if (app_mode != MODE_TUNING || app_clearance) return;

    if (button_take_press(BTN_NEXT))
        app_selected = (app_selected + 1U) % 3U;

    uint8_t up = button_take_press(BTN_PLUS);
    uint8_t down = button_take_press(BTN_MINUS);
    uint8_t *v = app_selected == 0U ? &app_draft.red :
                 app_selected == 1U ? &app_draft.green : &app_draft.yellow;

    if (up && !down && *v < HW_MAX_SECONDS) ++*v;
    if (down && !up && *v > HW_MIN_SECONDS) --*v;
    if (up || down) app_invalid = 0U;

    /* app_selected uses R/G/Y; LightColor uses R/Y/G: map explicitly. */
    LightColor selected = app_selected == 0U ? LIGHT_RED :
                          app_selected == 1U ? LIGHT_GREEN : LIGHT_YELLOW;
    if (!traffic_tuning_preview(selected)) fsm_fault();
}
