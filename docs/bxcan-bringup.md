
bxCAN is a CAN controller by **STMicroelectronics**.

## Peripherals setup

The clock to the GPIO pins wired to the bxCAN peripherals and the bxCAN peripherals itself are first enabled the clock signal via the RCC.

### RCC setup
We are using the **HSE (High Speed External)** 8MHz crystal oscillator and configuring it to get **72MHz** clock signal via the PLL.

### GPIO setup
The GPIO pins required to be configured are the CAN TX and CAN RX pins.

**CAN TX** - is set to output at 50MHz **slew rate**, with configuration set to alternate function push-pull, as it will be controlled by the bxCAN peripheral.
**CAN RX** - is set to input mode with configuration as "pull up down".

### Systick Setup
The SysTick Timer is built into the ARM Cortex-M3 processor core. 
It is a 24 bit down counter.
We require a 1ms tick, so the reload value is calculated accordingly:

$$\text{RELOAD} = \frac{f_{\text{clock}}}{f_{\text{tick}}} - 1$$$$\text{RELOAD = }\frac{72 MHz}{1 kHz}\text{ - 1}$$


The counter and interrupt are enabled.


## bxCAN setup
When the processor is initially powered, the bxCAN peripheral is in **sleep mode**.

To exit the sleep mode and enter the **initialization mode**, we clear the sleep bit and set the initialize bit in the `CAN_MCR` register, and wait for acknowledgement. We set the **timing bits** as required and request to leave initialization mode by clearing the initialize bit and wait for an acknowledgement to enter **normal mode**.

## bxCAN transmission function
The bxCAN has 3 mailboxes with each having:
- 11 bit standard identifier or 29 bit extended identifier
- upto 8 bytes of data as specified in  the `DLC[3:0]` bits  in the `CAN_TDTxR` register
- 2x 32-bit registers that hold the data `CAN_TDHxR` and `CAN_TDLxR`

The data and identifiers can be modified in a mailbox only when it is in **empty mode**.






