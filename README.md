# Bare Metal driver for bxCAN peripheral (by STMicroelectronics)

This project is a driver written in bare metal C using libopencm3 for the bxCAN CAN controller peripheral by STMicroelectronics.
This project, in its current stage is more like a test of the bxCAN peripheral. One version of this is a CAN transmitter only, and one is a receiver only.
Although this is not a full fledged driver, the concepts and code snippets from it can be used to build a driver.

## Tech Stack

- **Microcontrollers:** STM32F103C8T6 (Blue Pill, ARM Cortex-M3) & ESP32 (TWAI test node)
- **Transceiver:** SN65HVD230 (3.3 V CAN transceiver)
- **Protocol:** Classic CAN 2.0A (`bxCAN` peripheral, 11-bit standard IDs)
- **Language:** C (bare-metal, interrupt-driven)
- **Libraries & Frameworks:** `libopencm3` (STM32), ESP-IDF TWAI driver (ESP32 test transmitter)
- **Toolchain & Build:** `arm-none-eabi-gcc` (with `-g3` for macro inspection), GNU Make
- **Debugging & Hardware Bring-Up:** GDB (`arm-none-eabi-gdb`), OpenOCD, ST-Link, `PyCortexMDebug` + `STM32F103xx.svd`


## Documentation
- [Project bringup](docs/bxcan-bringup.md)