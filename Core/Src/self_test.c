#include "self_test.h"
#include "scheduler.h"
volatile uint32_t self_flags,self_done,self_pass,self_one_count,self_tie_count,self_cancel_count;
static uint32_t cancel_id,one_id,tie_id,one_tick,tie_tick;
static void one(void){++self_one_count;one_tick=SCH_GetTick();if(!self_tie_count)self_flags|=1U;}
static void tie(void){++self_tie_count;tie_tick=SCH_GetTick();if(self_one_count==1U)self_flags|=2U;}
static void canceled(void){++self_cancel_count;}
static void cancel(void){if(SCH_Delete_Task(cancel_id)==SCH_OK)self_flags|=4U; if(SCH_Delete_Task(cancel_id)==SCH_ERROR)self_flags|=8U;}
static void verify(void){
    if(self_one_count==1U&&self_tie_count==1U&&one_tick>=300U&&one_tick<=310U&&tie_tick>=300U&&tie_tick<=310U)self_flags|=16U;
    if(!self_cancel_count)self_flags|=32U;
    if(SCH_Delete_Task(one_id)==SCH_ERROR&&SCH_Delete_Task(tie_id)==SCH_ERROR)self_flags|=64U;
    self_pass=self_flags==127U;self_done=1;
}
uint8_t self_test_schedule(void){
    self_flags=self_done=self_pass=self_one_count=self_tie_count=self_cancel_count=0;
    one_id=SCH_Add_Task(one,300,0);tie_id=SCH_Add_Task(tie,300,0);cancel_id=SCH_Add_Task(canceled,200,0);
    return one_id&&tie_id&&cancel_id&&SCH_Add_Task(cancel,120,0)&&SCH_Add_Task(verify,425,0);
}
