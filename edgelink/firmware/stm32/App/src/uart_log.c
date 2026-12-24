#include "uart_log.h"
#include "stm32f446xx.h"

void UART2_Init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    GPIOA->MODER = (GPIOA->MODER & ~((3U << 4) | (3U << 6))) |
                   (2U << 4) | (2U << 6);
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~((0xFU << 8) | (0xFU << 12))) |
                   (7U << 8) | (7U << 12);
    USART2->BRR = 391U; /* 45 MHz PCLK1 / 115200 baud */
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void UART2_SendString(const char *str)
{
    while (*str != '\0') {
        while (!(USART2->SR & USART_SR_TXE)) { }
        USART2->DR = (uint8_t)*str++;
    }
}
