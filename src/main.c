#include "../libopencm3/include/libopencm3/stm32/rcc.h"
#include "../libopencm3/include/libopencm3/stm32/gpio.h"
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>
#include "../libopencm3/include/libopencm3/stm32/can.h"

#include <stdbool.h>

static volatile uint32_t system_millis = 0;
volatile int flag = 0;


void sys_tick_handler(void) {
    system_millis++;
}

void usb_lp_can_rx0_isr(void){
    flag = 1;
    can_disable_irq(CAN1,CAN_IER_FMPIE0);
}

static void systick_setup(void) {
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(rcc_ahb_frequency / 1000 - 1); /* 1 ms tick */
    systick_clear();
    systick_interrupt_enable();
    systick_counter_enable();
}

static void delay_ms(uint32_t ms) {
    uint32_t start = system_millis;
    while ((system_millis - start) < ms) {
        __asm__("nop");
    }
}

void rcc_setup(void){
    // rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_HSI_64MHZ]);
    rcc_clock_setup_pll(&rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]);
}

void bx_can_setup(void){
    //  Enable clock for GPIOA
    rcc_periph_clock_enable(RCC_GPIOA);

    //  Setup bxCAN pins
    gpio_set_mode(GPIOA,GPIO_MODE_OUTPUT_50_MHZ,GPIO_CNF_OUTPUT_ALTFN_PUSHPULL,GPIO_CAN1_TX);
    gpio_set_mode(GPIOA,GPIO_MODE_INPUT,GPIO_CNF_INPUT_FLOAT,GPIO_CAN1_RX);

    //  Enable clock for bxCAN peripheral
    rcc_periph_clock_enable(RCC_CAN1);

}

volatile int res = -1;
uint8_t data[50][8] = {0}; int i=0;

uint32_t id; bool ext; bool rtr; uint8_t fmi; uint8_t length; uint16_t timestamp;

int main(){

    rcc_setup();
    bx_can_setup();
    systick_setup();

    /* Transmission test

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

    uint8_t a = 100;

    while(1){

        can_transmit(CAN1,0,false,false, 1, &a);
        a++;

        delay_ms(10);

    }

    */

    // Receiving test

    //  Filters setup and enable interrupts
    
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

        can_filter_init(0,false,true,0,0,0,true);
    
        nvic_enable_irq(NVIC_USB_LP_CAN_RX0_IRQ);
    
        can_enable_irq(CAN1,CAN_IER_FMPIE0);
        
    uint8_t a = 100+56;

    while(1){
        if(flag){
            //  Receive CAN 
            can_receive(CAN1,0,true,&id,&ext,&rtr,&fmi,&length,data[i],&timestamp);
            i = i>= 49 ? 0 : i+1 ;
            flag = 0;
            can_enable_irq(CAN1,CAN_IER_FMPIE0);

        }
    }

    return 0;
}