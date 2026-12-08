#include "board_io.h"
#include "hardware_config.h"
#include "main.h"
extern I2C_HandleTypeDef hi2c1;
uint8_t board_button_raw(uint8_t i) {
    switch(i) {
        case 0: return HAL_GPIO_ReadPin(BTN_1_GPIO_Port,BTN_1_Pin)==GPIO_PIN_SET;
        case 1: return HAL_GPIO_ReadPin(BTN_2_GPIO_Port,BTN_2_Pin)==GPIO_PIN_SET;
        case 2: return HAL_GPIO_ReadPin(BTN_3_GPIO_Port,BTN_3_Pin)==GPIO_PIN_SET;
        case 3: return HAL_GPIO_ReadPin(BTN_4_GPIO_Port,BTN_4_Pin)==GPIO_PIN_SET;
        case 4: return HAL_GPIO_ReadPin(BTN_USER_GPIO_Port,BTN_USER_Pin)==GPIO_PIN_SET;
        default: return 0;
    }
}
void board_traffic_raw(uint8_t a,uint8_t b) {
    /* All 4 pins are GPIOB on this kit. A is bit 1, B bit 0. */
    uint32_t all=TL1_A_Pin|TL1_B_Pin|TL2_A_Pin|TL2_B_Pin;
    uint32_t set=((a&2U)?TL1_A_Pin:0U)|((a&1U)?TL1_B_Pin:0U)|
                 ((b&2U)?TL2_A_Pin:0U)|((b&1U)?TL2_B_Pin:0U);
    GPIOB->BSRR = set | ((all & ~set)<<16U);
}
void board_led(uint8_t i,uint8_t on) {
    if(i==0) HAL_GPIO_WritePin(LED_1_GPIO_Port,LED_1_Pin,on?GPIO_PIN_SET:GPIO_PIN_RESET);
    if(i==1) HAL_GPIO_WritePin(LED_2_GPIO_Port,LED_2_Pin,on?GPIO_PIN_SET:GPIO_PIN_RESET);
}
uint8_t board_i2c_write(uint8_t addr,const uint8_t *data,uint16_t size) {
    return HAL_I2C_Master_Transmit(&hi2c1,(uint16_t)addr<<1,(uint8_t *)data,size,HW_I2C_TIMEOUT_MS)==HAL_OK;
}
uint8_t board_i2c_read(uint8_t addr,uint8_t *data,uint16_t size) {
    return HAL_I2C_Master_Receive(&hi2c1,(uint16_t)addr<<1,data,size,HW_I2C_TIMEOUT_MS)==HAL_OK;
}
