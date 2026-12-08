#include "button.h"
#include "board_io.h"
#include "scheduler.h"
volatile uint8_t btn_ready,btn_raw[BUTTON_COUNT],btn_idle[BUTTON_COUNT],btn_pressed[BUTTON_COUNT];
volatile uint32_t btn_press_count[BUTTON_COUNT];
static uint8_t candidate[BUTTON_COUNT],stable[BUTTON_COUNT],samples[BUTTON_COUNT],press[BUTTON_COUNT],long_event[BUTTON_COUNT],long_sent[BUTTON_COUNT];
static uint32_t boot_tick,hold_start[BUTTON_COUNT];
void button_flush(void){for(uint8_t i=0;i<BUTTON_COUNT;i++){press[i]=long_event[i]=0;}}
void button_init(void){
    btn_ready=0;boot_tick=SCH_GetTick();button_flush();
    for(uint8_t i=0;i<BUTTON_COUNT;i++){
        candidate[i]=stable[i]=btn_raw[i]=btn_idle[i]=board_button_raw(i);
        samples[i]=btn_pressed[i]=long_sent[i]=0;btn_press_count[i]=hold_start[i]=0;
    }
}
void button_reading(void){
    uint32_t now=SCH_GetTick();uint8_t all_stable=1;
    for(uint8_t i=0;i<BUTTON_COUNT;i++){
        uint8_t raw=board_button_raw(i);btn_raw[i]=raw;
        if(raw!=candidate[i]){candidate[i]=raw;samples[i]=1;}else if(samples[i]<3U)++samples[i];
        if(samples[i]<3U){all_stable=0;continue;}
        if(!btn_ready){stable[i]=candidate[i];continue;}
        if(stable[i]!=candidate[i]){
            stable[i]=candidate[i];btn_pressed[i]=stable[i]!=btn_idle[i];
            if(btn_pressed[i]){press[i]=1;++btn_press_count[i];hold_start[i]=now;long_sent[i]=0;}
            else long_sent[i]=0;
        }
        if(btn_pressed[i]&&!long_sent[i]&&now-hold_start[i]>=100U){long_event[i]=1;long_sent[i]=1;}
    }
    if(!btn_ready&&all_stable&&now-boot_tick>=100U){
        for(uint8_t i=0;i<BUTTON_COUNT;i++)btn_idle[i]=stable[i];
        btn_ready=1;
    }
}
uint8_t button_take_press(uint8_t i){if(i>=BUTTON_COUNT)return 0;uint8_t r=press[i];press[i]=0;return r;}
uint8_t button_take_long(uint8_t i){if(i>=BUTTON_COUNT)return 0;uint8_t r=long_event[i];long_event[i]=0;return r;}
uint8_t button_down(uint8_t i){return i<BUTTON_COUNT?btn_pressed[i]:0;}
