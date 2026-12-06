#include "stm32c031_regs.h"

extern void UART2_Init(uint32_t pclk_hz, uint32_t baudrate);
extern void UART2_SendString(const char *str);
extern void SPI1_MasterInit(void);
extern void SPI1_ChipSelect(uint8_t assert_low);
extern uint8_t SPI1_TransferByte(uint8_t tx_data);

int main(void) {
    UART2_Init(12000000UL, 115200UL);
    SPI1_MasterInit();

    UART2_SendString("[BOOT] STM32C031 Bare-Metal UART & SPI Driver Ready\r\n");

    SPI1_ChipSelect(1U);
    uint8_t status_reg = SPI1_TransferByte(0x9FU);
    SPI1_ChipSelect(0U);

    if (status_reg != 0xFFU) {
        UART2_SendString("[SPI1] Peripheral response received\r\n");
    }

    while (1) {}
}
