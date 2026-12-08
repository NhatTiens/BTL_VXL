#ifndef DHT20_H
#define DHT20_H
#include <stdint.h>
extern volatile int32_t dht_temp_tenths;
extern volatile uint32_t dht_hum_tenths,dht_samples,dht_errors;
extern volatile uint8_t dht_valid,dht_status;
uint8_t dht20_crc(const uint8_t *data,uint8_t len);
uint8_t dht20_decode(const uint8_t frame[7],int32_t *temp,uint32_t *hum);
void dht20_init(void);
void dht20_run(void);
#endif
