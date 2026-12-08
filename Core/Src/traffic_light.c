#include "traffic_light.h"
#include "hardware_config.h"
#include "board_io.h"
volatile uint8_t traffic_map[2][3],traffic_ready,traffic_raw_code[2];
volatile uint32_t traffic_rejected;
static void raw(uint8_t a,uint8_t b){board_traffic_raw(a,b);traffic_raw_code[0]=a;traffic_raw_code[1]=b;}
void traffic_init(void){
    const uint8_t m[2][3]={{HW_R1_RED,HW_R1_YELLOW,HW_R1_GREEN},{HW_R2_RED,HW_R2_YELLOW,HW_R2_GREEN}};
    traffic_ready=0;traffic_rejected=0;
    for(uint8_t r=0;r<2;r++)for(uint8_t c=0;c<3;c++)traffic_map[r][c]=HW_USE_SAVED_MAP?m[r][c]:255U;
    if(HW_USE_SAVED_MAP&&traffic_map_valid(0)&&traffic_map_valid(1))
        raw(traffic_map[0][LIGHT_RED],traffic_map[1][LIGHT_RED]);
    else raw(0,0);
}
uint8_t traffic_map_valid(uint8_t r){
    if(r>=2)return 0;
    uint8_t a=traffic_map[r][0],b=traffic_map[r][1],c=traffic_map[r][2];
    return a<4&&b<4&&c<4&&a!=b&&a!=c&&b!=c;
}
uint8_t traffic_enable(void){traffic_ready=traffic_map_valid(0)&&traffic_map_valid(1);return traffic_ready?traffic_all_red():0;}
void traffic_calibration_raw(uint8_t a,uint8_t b){if(!traffic_ready&&a<4&&b<4)raw(a,b);}
uint8_t traffic_set_pair(LightColor a,LightColor b){
    if(!traffic_ready||!traffic_map_valid(0)||!traffic_map_valid(1)){++traffic_rejected;return 0;}
    /* For every normal phase, at least one road must be RED. */
    if((unsigned)a>LIGHT_GREEN||(unsigned)b>LIGHT_GREEN||(a!=LIGHT_RED&&b!=LIGHT_RED)){
        ++traffic_rejected;raw(traffic_map[0][LIGHT_RED],traffic_map[1][LIGHT_RED]);return 0;
    }
    raw(traffic_map[0][a],traffic_map[1][b]);return 1;
}
/* Dedicated bench preview. Normal traffic_set_pair interlock is unchanged. */
uint8_t traffic_tuning_preview(LightColor color){
    if(app_mode!=MODE_TUNING || app_clearance || !traffic_ready ||
       !traffic_map_valid(0) || !traffic_map_valid(1) ||
       (unsigned)color>LIGHT_GREEN){
        ++traffic_rejected;
        if(traffic_map_valid(0)&&traffic_map_valid(1))
            raw(traffic_map[0][LIGHT_RED],traffic_map[1][LIGHT_RED]);
        return 0;
    }
#if HW_TUNING_DUAL_PREVIEW
    raw(traffic_map[0][color],traffic_map[1][color]);
    return 1;
#else
    return traffic_set_pair(color,LIGHT_RED);
#endif
}
uint8_t traffic_all_red(void){return traffic_set_pair(LIGHT_RED,LIGHT_RED);}
uint8_t traffic_apply_phase(TrafficPhase p){
    switch(p){
        case PH_RED1_GREEN2:return traffic_set_pair(LIGHT_RED,LIGHT_GREEN);
        case PH_RED1_YELLOW2:return traffic_set_pair(LIGHT_RED,LIGHT_YELLOW);
        case PH_GREEN1_RED2:return traffic_set_pair(LIGHT_GREEN,LIGHT_RED);
        case PH_YELLOW1_RED2:return traffic_set_pair(LIGHT_YELLOW,LIGHT_RED);
        default:traffic_all_red();return 0;
    }
}
