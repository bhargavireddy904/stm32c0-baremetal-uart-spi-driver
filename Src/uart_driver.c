#include "stm32c031_regs.h"
#include "ring_buffer.h"

#define USART2_IRQn        28U
#define USART_ISR_RXNE     (1U << 5)
#define USART_ISR_TXE      (1U << 7)
#define USART_CR1_UE       (1U << 0)
#define USART_CR1_RE       (1U << 2)
#define USART_CR1_TE       (1U << 3)
#define USART_CR1_RXNEIE   (1U << 5)
#define USART_CR1_TXEIE    (1U << 7)

static RingBuffer_t rx_rb;
static RingBuffer_t tx_rb;

void UART2_Init(uint32_t pclk_hz, uint32_t baudrate) {
    RingBuffer_Init(&rx_rb);
    RingBuffer_Init(&tx_rb);

    /* Enable GPIOA and USART2 clocks */
    RCC->IOPENR  |= (1U << 0);
    RCC->APBENR1 |= (1U << 17);

    /* Configure PA2 (TX) and PA3 (RX) as Alternate Function AF1 */
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |=  ((2U << 4) | (2U << 6));
    GPIOA->AFRL  &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFRL  |=  ((1U << 8) | (1U << 12));

    /* Set baud rate and enable TX, RX, RXNE interrupt, and USART2 */
    USART2->BRR = (pclk_hz + (baudrate / 2U)) / baudrate;
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE | USART_CR1_UE;

    /* Enable USART2 interrupt in NVIC */
    *NVIC_ISER |= (1U << USART2_IRQn);
}

void UART2_SendByte(uint8_t byte) {
    while (!RingBuffer_Put(&tx_rb, byte)) {
        /* Wait until space opens in TX ring buffer */
    }
    USART2->CR1 |= USART_CR1_TXEIE;
}

void UART2_SendString(const char *str) {
    while (*str != '\0') {
        UART2_SendByte((uint8_t)*str++);
    }
}

void USART2_IRQHandler(void) {
    uint32_t isr = USART2->ISR;

    if ((isr & USART_ISR_RXNE) != 0U) {
        uint8_t rx_byte = (uint8_t)(USART2->RDR & 0xFFU);
        (void)RingBuffer_Put(&rx_rb, rx_byte);
    }

    if (((isr & USART_ISR_TXE) != 0U) && ((USART2->CR1 & USART_CR1_TXEIE) != 0U)) {
        uint8_t tx_byte;
        if (RingBuffer_Get(&tx_rb, &tx_byte)) {
            USART2->TDR = tx_byte;
        } else {
            USART2->CR1 &= ~USART_CR1_TXEIE;
        }
    }
}
