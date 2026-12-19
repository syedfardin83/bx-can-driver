#include "../libopencm3/include/libopencm3/stm32/rcc.h"
#include "../libopencm3/include/libopencm3/stm32/gpio.h"
#include "../libopencm3/include/libopencm3/stm32/can.h"

void rcc_setup(void){
    rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_HSI_64MHZ]);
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

int main(){

    rcc_setup();
    bx_can_setup();

    while(1){

    }

    return 0;
}