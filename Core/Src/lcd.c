#include "lcd.h"
#include "board_io.h"
#include "hardware_config.h"
#include "scheduler.h"
#include <string.h>
volatile uint8_t lcd_ready;
volatile uint32_t lcd_errors,lcd_frames;
static char desired[32],sent[32];
static uint8_t init_step,pos,addressed;
static uint32_t deadline;
static uint8_t nibble(uint8_t n,uint8_t rs){
    return HW_LCD_BACKLIGHT_ON|(rs?HW_LCD_RS:0U)|((n&1U)?HW_LCD_D4:0U)|((n&2U)?HW_LCD_D5:0U)|((n&4U)?HW_LCD_D6:0U)|((n&8U)?HW_LCD_D7:0U);
}
/* Start with E low, then high, then low, ensuring setup and hold time. */
static uint8_t half(uint8_t n){uint8_t b=nibble(n,0),f[3]={b,(uint8_t)(b|HW_LCD_E),b};return board_i2c_write(HW_LCD_ADDR,f,3);}
static uint8_t send(uint8_t b,uint8_t rs){
    uint8_t h=nibble(b>>4,rs),l=nibble(b&15U,rs);
    uint8_t f[6]={h,(uint8_t)(h|HW_LCD_E),h,l,(uint8_t)(l|HW_LCD_E),l};
    return board_i2c_write(HW_LCD_ADDR,f,6);
}
void lcd_init(void){lcd_ready=0;lcd_errors=lcd_frames=0;init_step=pos=addressed=0;deadline=SCH_GetTick()+10U;memset(desired,' ',32);memset(sent,0,32);}
void lcd_set_lines(const char *a,const char *b){
    const char *lines[2]={a,b};
    for(uint8_t r=0;r<2;r++){uint8_t done=0;for(uint8_t c=0;c<16;c++){if(!done&&lines[r][c]=='\0')done=1;desired[r*16U+c]=done?' ':lines[r][c];}}
}
static void failed(uint32_t now){++lcd_errors;lcd_ready=0;init_step=pos=addressed=0;deadline=now+100U;memset(sent,0,32);}
void lcd_run(void){
    uint32_t now=SCH_GetTick();
    if(now-deadline>=0x80000000U)return;
    if(!lcd_ready){
        static const uint8_t init[]={3,3,3,2,0x28,0x08,0x01,0x06,0x0c};
        uint8_t ok=init_step<4?half(init[init_step]):send(init[init_step],0);
        if(!ok){failed(now);return;}
        deadline=now+1U;
        if(++init_step==sizeof(init)){lcd_ready=1;pos=addressed=0;}
        return;
    }
    if(!addressed){
        uint8_t i;
        for(i=0;i<32;i++)if(desired[i]!=sent[i])break;
        if(i==32)return;
        pos=i;
        if(!send((uint8_t)(0x80U|(pos<16?pos:0x40U+pos-16U)),0)){failed(now);return;}
        addressed=1;return;
    }
    if(!send((uint8_t)desired[pos],1)){failed(now);return;}
    sent[pos]=desired[pos];
    if(pos==15U||pos==31U||desired[pos+1U]==sent[pos+1U]){addressed=0;++lcd_frames;}else ++pos;
}
