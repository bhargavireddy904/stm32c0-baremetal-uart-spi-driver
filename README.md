# Bare-Metal STM32C0 Register-Level UART & SPI Driver
Zero-HAL peripheral drivers written from scratch in Embedded C for the **STM32C031C6 (ARM Cortex-M0+)** using volatile memory-mapped register structures per the STM32 Reference Manual (RM0490).
## Architecture & Key Features
- Custom Register Map (`Inc/stm32c031_regs.h`): Direct pointer-to-struct overlays for `RCC`, `GPIOA`, `USART2`, `SPI1`, and `NVIC_ISER`.
- Interrupt-Driven UART (`Src/uart_driver.c`):Non-blocking 115200 bps serial driver backed by a lock-free power-of-2 circular ring buffer (`USART2_IRQHandler`).
- Full-Duplex SPI Master (`Src/spi_driver.c`): Software slave management (`SSM/SSI`), atomic chip-select control via `BSRR`, and 8-bit `FRXTH` FIFO threshold configuration.
