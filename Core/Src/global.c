#include "global.h"
#include "hardware_config.h"
volatile AppMode app_mode;
volatile TrafficPhase app_phase;
volatile uint8_t app_clearance,app_selected,app_invalid;
TrafficTimes app_times,app_draft;
volatile uint32_t app_mode_changes,app_phase_changes,app_faults;
uint8_t times_valid(TrafficTimes t) {
    return t.red>=HW_MIN_SECONDS && t.red<=HW_MAX_SECONDS &&
           t.green>=HW_MIN_SECONDS && t.green<=HW_MAX_SECONDS &&
           t.yellow>=HW_MIN_SECONDS && t.yellow<=HW_MAX_SECONDS &&
           (unsigned)t.red==(unsigned)t.green+t.yellow;
}
void global_init(void) {
    app_mode=MODE_CALIBRATION;app_phase=PH_RED1_GREEN2;
    app_clearance=app_selected=app_invalid=0;
    app_times=(TrafficTimes){8,5,3};app_draft=app_times;
    app_mode_changes=app_phase_changes=app_faults=0;
}
