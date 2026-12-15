/* EdgeLink STM32 Firmware - Phase 1: LED blink + UART hello */
#include "stm32f446xx.h"

extern uint32_t SystemCoreClock;
void SystemCoreClockUpdate(void);
void SystemClock_Config(void);
void UART2_Init(void);
void UART2_SendString(const char *str);
void Delay_ms(uint32_t ms);

int main(void)
{
    SystemClock_Config();
    UART2_Init();

    /* Enable GPIOA clock for LED (PA5) */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* Configure PA5 as output (User LED LD2) */
    GPIOA->MODER &= ~(3U << (5 * 2));
    GPIOA->MODER |=  (1U << (5 * 2));  /* Output mode */

    UART2_SendString("EdgeLink firmware starting...\r\n");

    while (1) {
        /* Toggle LED */
        GPIOA->ODR ^= (1U << 5);
        UART2_SendString("LED toggle\r\n");
        Delay_ms(500);
    }
}

/* HSI 16MHz -> PLL -> 180MHz system clock */
void SystemClock_Config(void)
{
    /* Enable HSE (8MHz external crystal on Nucleo) */
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY));

    /* Flash latency for 180MHz: 5 wait states */
    FLASH->ACR = (FLASH->ACR & ~0x7) | FLASH_ACR_LATENCY_5WS | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;

    /* PLL: HSE/8 * 360 / 2 = 180MHz */
    RCC->PLLCFGR = (8U << 0) | (360U << 6) | (0U << 16) | (4U << 24) | RCC_PLLCFGR_PLLSRC_HSE;

    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    /* Switch to PLL; APB1 = /4 (45MHz max), APB2 = /2 (90MHz max) */
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_SW | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2))
              | RCC_CFGR_SW_PLL | (5U << 10) | (4U << 13);
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

    SystemCoreClockUpdate();
}

/* USART2 init: 115200 baud, 8N1, connected to ST-LINK VCP */
void UART2_Init(void)
{
    /* Enable clocks */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* PA2 = USART2_TX, PA3 = USART2_RX (AF7) */
    GPIOA->MODER &= ~((3U << (2*2)) | (3U << (3*2)));
    GPIOA->MODER |=  ((2U << (2*2)) | (2U << (3*2)));  /* Alternate function */
    GPIOA->AFR[0] &= ~((0xFU << (2*4)) | (0xFU << (3*4)));
    GPIOA->AFR[0] |=  ((7U << (2*4)) | (7U << (3*4)));  /* AF7 = USART2 */

    /* Baud rate: PCLK1 = 45MHz, 45MHz / 115200 = 390.6 -> 391 */
    USART2->BRR = 391;

    /* Enable TX, RX, USART */
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void UART2_SendString(const char *str)
{
    while (*str) {
        while (!(USART2->SR & USART_SR_TXE));
        USART2->DR = *str++;
    }
}

/* Simple blocking delay using SysTick (assuming 180MHz) */
void Delay_ms(uint32_t ms)
{
    SysTick->LOAD = 180000 - 1;  /* 1ms at 180MHz */
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    for (uint32_t i = 0; i < ms; i++) {
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
    }
    SysTick->CTRL = 0;
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) { }
}

void SysTick_Handler(void) { }
void NMI_Handler(void) { }
void HardFault_Handler(void) { Error_Handler(); }
void MemManage_Handler(void) { Error_Handler(); }
void BusFault_Handler(void) { Error_Handler(); }
void UsageFault_Handler(void) { Error_Handler(); }
void SVC_Handler(void) { }
void DebugMon_Handler(void) { }
void PendSV_Handler(void) { }