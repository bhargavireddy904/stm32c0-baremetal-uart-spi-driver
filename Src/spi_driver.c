#include "stm32c031_regs.h"

#define SPI_CR1_MSTR      (1U << 2)
#define SPI_CR1_SPE       (1U << 6)
#define SPI_CR1_SSI       (1U << 8)
#define SPI_CR1_SSM       (1U << 9)
#define SPI_CR2_FRXTH     (1U << 12)
#define SPI_SR_RXNE       (1U << 0)
#define SPI_SR_TXE        (1U << 1)

void SPI1_MasterInit(void) {
    /* Enable GPIOA and SPI1 clocks */
    RCC->IOPENR  |= (1U << 0);
    RCC->APBENR2 |= (1U << 12);

    /* PA4 as Manual CS (Output Push-Pull), high by default */
    GPIOA->MODER &= ~(3U << 8);
    GPIOA->MODER |=  (1U << 8);
    GPIOA->BSRR   =  (1U << 4);

    /* PA5 (SCK), PA6 (MISO), PA7 (MOSI) as Alternate Function AF0 */
    GPIOA->MODER &= ~((3U << 10) | (3U << 12) | (3U << 14));
    GPIOA->MODER |=  ((2U << 10) | (2U << 12) | (2U << 14));
    GPIOA->AFRL  &= ~((0xFU << 20) | (0xFU << 24) | (0xFU << 28));

    /* Master mode, Baud = fPCLK/8, Software NSS, 8-bit RXNE threshold */
    SPI1->CR1 = SPI_CR1_MSTR | (2U << 3) | SPI_CR1_SSM | SPI_CR1_SSI;
    SPI1->CR2 = (7U << 8) | SPI_CR2_FRXTH;
    SPI1->CR1 |= SPI_CR1_SPE;
}

void SPI1_ChipSelect(uint8_t assert_low) {
    if (assert_low != 0U) {
        GPIOA->BSRR = (1U << (4U + 16U)); /* Atomic reset PA4 */
    } else {
        GPIOA->BSRR = (1U << 4U);          /* Atomic set PA4 */
    }
}

uint8_t SPI1_TransferByte(uint8_t tx_data) {
    while ((SPI1->SR & SPI_SR_TXE) == 0U) {}
    *(__IO uint8_t *)&SPI1->DR = tx_data;

    while ((SPI1->SR & SPI_SR_RXNE) == 0U) {}
    return *(__IO uint8_t *)&SPI1->DR;
}
