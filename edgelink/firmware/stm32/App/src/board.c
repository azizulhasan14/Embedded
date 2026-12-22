#include "board.h"
#include "stm32f446xx.h"
#include "i2c.h"

extern uint32_t SystemCoreClock;
void SystemCoreClockUpdate(void);

static void system_clock_init(void)
{
    /* 1. Enable HSE */
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY)) { }

    /* Select scale 1 while HSI/HSE is the system clock; it becomes active with PLL on. */
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    PWR->CR = (PWR->CR & ~PWR_CR_VOS_Msk) | PWR_CR_VOS_SCALE1;

    /* 3. Configure PLL while PLL is off:
     *    PLLM[5:0]   = 8   (bits 5:0)
     *    PLLN[14:6]  = 360 (bits 14:6)
     *    PLLP[17:16] = 0   (div 2 -> 180 MHz with 8 MHz HSE)
     *    PLLQ[27:24] = 8   (bits 27:24)
     */
    RCC->CR &= ~RCC_CR_PLLON;
    while (RCC->CR & RCC_CR_PLLRDY) { }

    RCC->PLLCFGR = 8U |
                   (360U << 6) |
                   (0U << 16) |
                   (8U << 24) |
                   RCC_PLLCFGR_PLLSRC_HSE;

    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)) { }
    while (!(PWR->CSR & PWR_CSR_VOSRDY)) { }

    /* Over-Drive is required for STM32F446 operation above 168 MHz. */
    PWR->CR |= PWR_CR_ODEN;
    while (!(PWR->CSR & PWR_CSR_ODRDY)) { }
    PWR->CR |= PWR_CR_ODSWEN;
    while (!(PWR->CSR & PWR_CSR_ODSWRDY)) { }

    /* 4. Flash latency (5 wait states for 180 MHz) & caches */
    FLASH->ACR = (FLASH->ACR & ~0x7U) |
                 FLASH_ACR_LATENCY_5WS |
                 FLASH_ACR_PRFTEN |
                 FLASH_ACR_ICEN |
                 FLASH_ACR_DCEN;

    /* 5. APB1 div 4 (5U << 10), APB2 div 2 (4U << 13), switch SYSCLK to PLL */
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_SW | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2)) |
                RCC_CFGR_SW_PLL |
                (5U << 10) |
                (4U << 13);
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) { }

    SystemCoreClockUpdate();
}

static void gpio_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | (1U << 1) | (1U << 2); /* GPIOA/B/C */

    /* LD2 PA5 output */
#if defined(GPIO_MODER_MODE5_OUT)
    GPIOA->MODER = (GPIOA->MODER & ~(3U << 10)) | GPIO_MODER_MODE5_OUT;
#else
    GPIOA->MODER = (GPIOA->MODER & ~(3U << 10)) | (1U << 10);
#endif

    /* B1 PC13 input + pull-up */
    GPIOC->MODER &= ~(3U << 26);
    GPIOC->PUPDR = (GPIOC->PUPDR & ~(3U << 26)) | (1U << 26);
}

void Board_Init(void)
{
    system_clock_init();
    gpio_init();
    I2C1_Init();
}

void Board_StatusLedToggle(void)
{
    GPIOA->ODR ^= (1U << 5);
}

bool Board_UserButtonPressed(void)
{
    return (GPIOC->IDR & (1U << 13)) == 0U;
}

void Board_DelayMs(uint32_t ms)
{
    if (ms == 0U) {
        return;
    }

    uint32_t ticks = SystemCoreClock / 1000U;
    if (ticks == 0U) {
        ticks = 1U;
    } else if (ticks > 0x01000000U) {
        ticks = 0x01000000U; /* 24-bit SysTick max reload + 1 */
    }

    SysTick->LOAD = ticks - 1U;
    SysTick->VAL = 0U;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    for (uint32_t i = 0U; i < ms; ++i) {
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)) { }
    }

    SysTick->CTRL = 0U;
}
