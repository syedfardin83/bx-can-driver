#include "../libopencm3/include/libopencm3/stm32/rcc.h"
#include "../libopencm3/include/libopencm3/stm32/gpio.h"
#include "../libopencm3/include/libopencm3/stm32/can.h"

#include <stdbool.h>

void rcc_setup(void){
    // rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_HSI_64MHZ]);
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);
}

void bx_can_setup(void){
    //  Enable clock for GPIOA
    rcc_periph_clock_enable(RCC_GPIOA);

    //  Setup bxCAN pins
    gpio_set_mode(GPIOA,GPIO_MODE_OUTPUT_50_MHZ,GPIO_CNF_OUTPUT_ALTFN_PUSHPULL,GPIO_CAN1_TX);
    gpio_set_mode(GPIOA,GPIO_MODE_INPUT,GPIO_CNF_INPUT_PULL_UPDOWN,GPIO_CAN1_RX);

    //  Enable clock for bxCAN peripheral
    rcc_periph_clock_enable(RCC_CAN1);

}

volatile int res = -1;

int main(){

    rcc_setup();
    bx_can_setup();

    res = can_init(
        CAN1,
        false,
        true,
        false,
        false,
        false,
        false,
        CAN_BTR_SJW_1TQ,
        CAN_BTR_TS1_13TQ, 
        CAN_BTR_TS2_4TQ,
        4,
        false,
        false);

    volatile int a = 1+2+3;
    a++;
    a+=1;

    while(1){

    }

    return 0;
}