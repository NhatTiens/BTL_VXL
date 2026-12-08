#include "display.h"
#include "global.h"
#include "lcd.h"
#include "dht20.h"
#include "calibration.h"
#include "traffic_light.h"
#include "button.h"
#include "software_timer.h"
#include <stdio.h>
void display_run(void){
    char a[32],b[32];
    if(app_mode==MODE_CALIBRATION){
        if(!btn_ready){lcd_set_lines("CAL: release key","Wait 1 second");return;}
        snprintf(a,sizeof(a),"CAL L%u AB:%u%u",(unsigned)cal_road+1,(unsigned)(cal_code>>1),(unsigned)(cal_code&1));
        if(cal_error)snprintf(b,sizeof(b),"Check R/Y/G map");
        else {
            char c[3];
            for(uint8_t i=0;i<3;i++){uint8_t v=traffic_map[cal_road][i];c[i]=v<4?(char)('0'+v):'-';}
            snprintf(b,sizeof(b),"R:%c Y:%c G:%c",c[0],c[1],c[2]);
        }
    }else if(app_mode==MODE_TUNING){
        snprintf(a,sizeof(a),"SET %s %s",app_selected==0?"RED":app_selected==1?"GREEN":"YELLOW",app_invalid?"ERR":"");
        snprintf(b,sizeof(b),"R:%02u G:%02u Y:%02u",(unsigned)app_draft.red,(unsigned)app_draft.green,(unsigned)app_draft.yellow);
    }else if(app_mode==MODE_FAULT){snprintf(a,sizeof(a),"SYSTEM FAULT");snprintf(b,sizeof(b),"Reset required");}
    else{
        const char *phase=app_clearance?"R/R":app_phase==PH_RED1_GREEN2?"R/G":app_phase==PH_RED1_YELLOW2?"R/Y":app_phase==PH_GREEN1_RED2?"G/R":"Y/R";
        if(app_mode==MODE_AUTOMATIC)snprintf(a,sizeof(a),"AUTO %s %02lus",phase,(unsigned long)((timer_remaining(TIMER_PHASE)+99U)/100U));
        else snprintf(a,sizeof(a),"MANUAL %s",phase);
        if(dht_valid){int32_t t=dht_temp_tenths;uint32_t m=(uint32_t)(t<0?-t:t);
            snprintf(b,sizeof(b),"T:%s%lu.%lu H:%lu%%",t<0?"-":"",(unsigned long)(m/10U),(unsigned long)(m%10U),(unsigned long)((dht_hum_tenths+5U)/10U));}
        else snprintf(b,sizeof(b),"DHT: no data");
    }
    lcd_set_lines(a,b);
}
