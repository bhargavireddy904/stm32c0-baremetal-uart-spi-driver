#ifndef STM32C031_REGS_H
#define STM32C031_REGS_H

#include <stdint.h>

#define __IO volatile

/* Peripheral Base Addresses (STM32C031 Reference Manual RM0490) */
#define PERIPH_BASE           (0x40000000UL)
#define APBPERIPH_BASE        (PERIPH_BASE)
#define AHBPERIPH_BASE        (PERIPH_BASE + 0x00020000UL)
#define IOPORT_BASE           (0x50000000UL)

#define USART2_BASE           (APBPERIPH_BASE + 0x00004400UL)
#define SPI1_BASE             (APBPERIPH_BASE + 0x00013000UL)
#define RCC_BASE              (AHBPERIPH_BASE + 0x00001000UL)
#define GPIOA_BASE            (IOPORT_BASE + 0x00000000UL)
#define NVIC_ISER_BASE        (0xE000E100UL)

typedef struct {
    __IO uint32_t CR;
    __IO uint32_t ICSCR;
    __IO uint32_t CFGR;
    uint32_t      RESERVED0[3];
    __IO uint32_t CIER;
    __IO uint32_t CIFR;
    __IO uint32_t CICR;
    __IO uint32_t IOPRSTR;
    __IO uint32_t AHBRSTR;
    __IO uint32_t APBRSTR1;
    __IO uint32_t APBRSTR2;
    __IO uint32_t IOPENR;
    __IO uint32_t AHBENR;
    __IO uint32_t APBENR1;
    __IO uint32_t APBENR2;
} RCC_TypeDef;

typedef struct {
    __IO uint32_t MODER;
    __IO uint32_t OTYPER;
    __IO uint32_t OSPEEDR;
    __IO uint32_t PUPDR;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t LCKR;
    __IO uint32_t AFRL;
    __IO uint32_t AFRH;
    __IO uint32_t BRR;
} GPIO_TypeDef;

typedef struct {
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t CR3;
    __IO uint32_t BRR;
    __IO uint32_t GTPR;
    __IO uint32_t RTOR;
    __IO uint32_t RQR;
    __IO uint32_t ISR;
    __IO uint32_t ICR;
    __IO uint32_t RDR;
    __IO uint32_t TDR;
    __IO uint32_t PRESC;
} USART_TypeDef;

typedef struct {
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SR;
    __IO uint32_t DR;
    __IO uint32_t CRCPR;
    __IO uint32_t RXCRCR;
    __IO uint32_t TXCRCR;
} SPI_TypeDef;

#define RCC         ((RCC_TypeDef *) RCC_BASE)
#define GPIOA       ((GPIO_TypeDef *) GPIOA_BASE)
#define USART2      ((USART_TypeDef *) USART2_BASE)
#define SPI1        ((SPI_TypeDef *) SPI1_BASE)
#define NVIC_ISER   ((__IO uint32_t *) NVIC_ISER_BASE)

#endif /* STM32C031_REGS_H */
