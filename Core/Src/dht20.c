#include "dht20.h"
#include "board_io.h"
#include "hardware_config.h"
#include "scheduler.h"
volatile int32_t dht_temp_tenths;
volatile uint32_t dht_hum_tenths,dht_samples,dht_errors;
volatile uint8_t dht_valid,dht_status;
static uint32_t deadline,start;
static uint8_t waiting;
uint8_t dht20_crc(const uint8_t *data,uint8_t len){
    uint8_t crc=0xffU;
    for(uint8_t i=0;i<len;i++){
        crc^=data[i];
        for(uint8_t b=0;b<8;b++)crc=(crc&0x80U)?(uint8_t)((crc<<1)^0x31U):(uint8_t)(crc<<1);
    }
    return crc;
}
uint8_t dht20_decode(const uint8_t f[7],int32_t *t,uint32_t *h){
    if((f[0]&0x80U)||!(f[0]&0x08U)||dht20_crc(f,6)!=f[6])return 0;
    uint32_t rh=((uint32_t)f[1]<<12)|((uint32_t)f[2]<<4)|(f[3]>>4);
    uint32_t rt=((uint32_t)(f[3]&15U)<<16)|((uint32_t)f[4]<<8)|f[5];
    *h=(rh*1000U+524288U)/1048576U;
    *t=(int32_t)((rt*2000U+524288U)/1048576U)-500;
    return 1;
}
void dht20_init(void){dht_valid=dht_status=waiting=0;dht_samples=dht_errors=0;dht_temp_tenths=0;dht_hum_tenths=0;deadline=SCH_GetTick()+20U;start=0;}
static void fail(uint32_t now){++dht_errors;dht_valid=0;waiting=0;deadline=now+200U;}
void dht20_run(void){
    uint32_t now=SCH_GetTick();
    if(now-deadline>=0x80000000U)return;
    if(!waiting){
        const uint8_t cmd[3]={0xac,0x33,0x00};
        if(!board_i2c_write(HW_DHT_ADDR,cmd,3)){fail(now);return;}
        start=SCH_GetTick();deadline=start+10U;waiting=1;return;
    }
    uint8_t f[7];int32_t t;uint32_t h;
    if(!board_i2c_read(HW_DHT_ADDR,f,7)){fail(now);return;}
    dht_status=f[0];
    if((f[0]&0x80U)&&now-start<30U){deadline=now+2U;return;}
    if(!dht20_decode(f,&t,&h)){fail(now);return;}
    dht_temp_tenths=t;dht_hum_tenths=h;dht_valid=1;++dht_samples;
    waiting=0;deadline=start+200U;
}
