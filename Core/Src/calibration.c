#include "calibration.h"
#include "traffic_light.h"
#include "button.h"
#include "board_io.h"
volatile uint8_t cal_road,cal_code,cal_done,cal_error;
static void show(void){
    uint8_t other=traffic_map_valid(0)?traffic_map[0][LIGHT_RED]:0;
    traffic_calibration_raw(cal_road?other:cal_code,cal_road?cal_code:0);
    board_led(0,traffic_map_valid(cal_road));board_led(1,cal_road);
}
void calibration_init(void){cal_road=cal_code=cal_done=cal_error=0;show();}
uint8_t calibration_run(void){
    if(!btn_ready)return 0;
    if(button_take_press(BTN_MODE)){cal_code=(cal_code+1U)%4U;cal_error=0;}
    if(button_take_press(BTN_NEXT)){traffic_map[cal_road][LIGHT_RED]=cal_code;cal_error=0;}
    if(button_take_press(BTN_PLUS)){traffic_map[cal_road][LIGHT_YELLOW]=cal_code;cal_error=0;}
    if(button_take_press(BTN_MINUS)){traffic_map[cal_road][LIGHT_GREEN]=cal_code;cal_error=0;}
    if(button_take_press(BTN_BACK)){
        if(!traffic_map_valid(cal_road))cal_error=1;
        else if(cal_road==0){cal_road=1;cal_code=0;cal_error=0;button_flush();}
        else if(traffic_enable()){cal_done=1;button_flush();return 1;}
    }
    show();return 0;
}
