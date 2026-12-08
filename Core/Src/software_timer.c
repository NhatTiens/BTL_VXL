#include "software_timer.h"
#include "scheduler.h"
static uint32_t deadlines[SOFT_TIMER_COUNT];
static uint8_t active[SOFT_TIMER_COUNT];
volatile uint8_t timer_flag[SOFT_TIMER_COUNT];
void software_timer_init(void){for(uint8_t i=0;i<SOFT_TIMER_COUNT;i++)stopTimer(i);}
void setTimer(uint8_t id,uint32_t ticks){
    if(id>=SOFT_TIMER_COUNT)return;
    if(ticks>0x7fffffffU)ticks=0x7fffffffU;
    deadlines[id]=SCH_GetTick()+ticks;active[id]=ticks!=0;timer_flag[id]=ticks==0;
}
void stopTimer(uint8_t id){if(id<SOFT_TIMER_COUNT){active[id]=0;timer_flag[id]=0;deadlines[id]=0;}}
uint32_t timer_remaining(uint8_t id){
    if(id>=SOFT_TIMER_COUNT||!active[id])return 0;
    uint32_t rem=deadlines[id]-SCH_GetTick();return rem<=0x7fffffffU?rem:0;
}
void software_timer_run(void){
    uint32_t now=SCH_GetTick();
    for(uint8_t i=0;i<SOFT_TIMER_COUNT;i++)if(active[i] && (now-deadlines[i])<0x80000000U){active[i]=0;timer_flag[i]=1;}
}
