/* Minimal STM32F446xx device header for compilation */
#ifndef STM32F446xx_H
#define STM32F446xx_H

#include <stdint.h>
#include "core_cm4.h"

/* Peripheral base addresses */
#define PERIPH_BASE           0x40000000UL
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)

/* RCC */
#define RCC_BASE              (AHB1PERIPH_BASE + 0x3800UL)
#define RCC                   ((RCC_TypeDef *) RCC_BASE)

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    volatile uint32_t RESERVED0;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t AHB3ENR;
    volatile uint32_t RESERVED2;
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t RESERVED3[2];
    volatile uint32_t AHB1LPENR;
    volatile uint32_t AHB2LPENR;
    volatile uint32_t AHB3LPENR;
    volatile uint32_t RESERVED4;
    volatile uint32_t APB1LPENR;
    volatile uint32_t APB2LPENR;
    volatile uint32_t RESERVED5[2];
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
    volatile uint32_t RESERVED6[2];
    volatile uint32_t SSCGR;
    volatile uint32_t PLLI2SCFGR;
    volatile uint32_t PLLSAICFGR;
    volatile uint32_t DCKCFGR;
    volatile uint32_t CKGATENR;
    volatile uint32_t DCKCFGR2;
} RCC_TypeDef;

/* RCC register bits */
#define RCC_CR_HSION          (1U << 0)
#define RCC_CR_HSIRDY         (1U << 1)
#define RCC_CR_HSEON          (1U << 16)
#define RCC_CR_HSERDY         (1U << 17)
#define RCC_CR_HSEBYP         (1U << 18)
#define RCC_CR_CSSON          (1U << 19)
#define RCC_CR_PLLON          (1U << 24)
#define RCC_CR_PLLRDY         (1U << 25)

#define RCC_CFGR_SW_HSI       (0U << 0)
#define RCC_CFGR_SW_HSE       (1U << 0)
#define RCC_CFGR_SW_PLL       (2U << 0)
#define RCC_CFGR_SWS_HSI      (0U << 2)
#define RCC_CFGR_SWS_HSE      (1U << 2)
#define RCC_CFGR_SWS_PLL      (2U << 2)
#define RCC_CFGR_HPRE_DIV1    (0U << 4)
#define RCC_CFGR_PPRE1_DIV1   (0U << 10)
#define RCC_CFGR_PPRE2_DIV1   (0U << 13)

#define RCC_PLLCFGR_PLLSRC_HSI (0U << 22)
#define RCC_PLLCFGR_PLLSRC_HSE (1U << 22)

#define RCC_CFGR_SW           (3U << 0)
#define RCC_CFGR_SW_HSI       (0U << 0)
#define RCC_CFGR_SW_HSE       (1U << 0)
#define RCC_CFGR_SW_PLL       (2U << 0)
#define RCC_CFGR_SWS          (3U << 2)
#define RCC_CFGR_SWS_HSI      (0U << 2)
#define RCC_CFGR_SWS_HSE      (1U << 2)
#define RCC_CFGR_SWS_PLL      (2U << 2)
#define RCC_CFGR_HPRE         (15U << 4)
#define RCC_CFGR_PPRE1        (7U << 10)
#define RCC_CFGR_PPRE2        (7U << 13)

/* RCC AHB1/APB1 enable bits */
#define RCC_AHB1ENR_GPIOAEN   (1U << 0)
#define RCC_APB1ENR_USART2EN  (1U << 17)
#define RCC_APB1ENR_TIM2EN    (1U << 0)
#define RCC_APB1ENR_PWREN     (1U << 28)
#define RCC_APB2ENR_SYSCFGEN  (1U << 14)

/* PWR clock and voltage scaling / Over-Drive control (STM32F446). */
#define PWR_CR_VOS_Msk        (3U << 14)
#define PWR_CR_VOS_SCALE1     (3U << 14)
#define PWR_CR_ODEN           (1U << 16)
#define PWR_CR_ODSWEN         (1U << 17)
#define PWR_CSR_VOSRDY        (1U << 14)
#define PWR_CSR_ODRDY         (1U << 16)
#define PWR_CSR_ODSWRDY       (1U << 17)

#define RCC_PLLCFGR_PLLM      (63U << 0)
#define RCC_PLLCFGR_PLLN      (511U << 6)
#define RCC_PLLCFGR_PLLP      (3U << 16)
#define RCC_PLLCFGR_PLLQ      (15U << 24)
#define RCC_PLLCFGR_PLLR      (7U << 28)
#define RCC_PLLCFGR_PLLSRC    (1U << 22)

/* FLASH */
#define FLASH_BASE            (AHB1PERIPH_BASE + 0x3C00UL)
#define FLASH                 ((FLASH_TypeDef *) FLASH_BASE)

typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t OPTCR;
} FLASH_TypeDef;

#define FLASH_ACR_LATENCY_0WS  (0U << 0)
#define FLASH_ACR_LATENCY_1WS  (1U << 0)
#define FLASH_ACR_LATENCY_2WS  (2U << 0)
#define FLASH_ACR_LATENCY_3WS  (3U << 0)
#define FLASH_ACR_LATENCY_4WS  (4U << 0)
#define FLASH_ACR_LATENCY_5WS  (5U << 0)
#define FLASH_ACR_PRFTEN       (1U << 8)
#define FLASH_ACR_ICEN         (1U << 9)
#define FLASH_ACR_DCEN         (1U << 10)

/* GPIO */
#define GPIOA_BASE            (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE            (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE            (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE            (AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE            (AHB1PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE            (AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE            (AHB1PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE            (AHB1PERIPH_BASE + 0x1C00UL)

#define GPIOA                 ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB                 ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC                 ((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD                 ((GPIO_TypeDef *) GPIOD_BASE)
#define GPIOE                 ((GPIO_TypeDef *) GPIOE_BASE)
#define GPIOF                 ((GPIO_TypeDef *) GPIOF_BASE)
#define GPIOG                 ((GPIO_TypeDef *) GPIOG_BASE)
#define GPIOH                 ((GPIO_TypeDef *) GPIOH_BASE)

typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_TypeDef;

/* GPIO register bits */
#define GPIO_MODER_MODE5_OUT  (1U << (5 * 2))

/* SPI */
#define SPI1_BASE             (APB2PERIPH_BASE + 0x3000UL)
#define SPI2_BASE             (APB1PERIPH_BASE + 0x3800UL)
#define SPI3_BASE             (APB1PERIPH_BASE + 0x3C00UL)

#define SPI1                  ((SPI_TypeDef *) SPI1_BASE)
#define SPI2                  ((SPI_TypeDef *) SPI2_BASE)
#define SPI3                  ((SPI_TypeDef *) SPI3_BASE)

/* TIM2 */
#define TIM2_BASE             (APB1PERIPH_BASE + 0x0000UL)
#define TIM2                  ((TIM_TypeDef *) TIM2_BASE)

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
} TIM_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t CRCPR;
    volatile uint32_t RXCRCR;
    volatile uint32_t TXCRCR;
    volatile uint32_t I2SCFGR;
    volatile uint32_t I2SPR;
} SPI_TypeDef;

/* USART */
#define USART1_BASE           (APB2PERIPH_BASE + 0x1000UL)
#define USART2_BASE           (APB1PERIPH_BASE + 0x4400UL)
#define USART3_BASE           (APB1PERIPH_BASE + 0x4800UL)

#define USART1                ((USART_TypeDef *) USART1_BASE)
#define USART2                ((USART_TypeDef *) USART2_BASE)
#define USART3                ((USART_TypeDef *) USART3_BASE)

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

/* USART register bits */
#define USART_SR_TXE          (1U << 7)
#define USART_CR1_UE          (1U << 13)
#define USART_CR1_TE          (1U << 3)
#define USART_CR1_RE          (1U << 2)

/* I2C */
#define I2C1_BASE             (APB1PERIPH_BASE + 0x5400UL)
#define I2C2_BASE             (APB1PERIPH_BASE + 0x5800UL)

#define I2C1                  ((I2C_TypeDef *) I2C1_BASE)
#define I2C2                  ((I2C_TypeDef *) I2C2_BASE)

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t OAR1;
    volatile uint32_t OAR2;
    volatile uint32_t DR;
    volatile uint32_t SR1;
    volatile uint32_t SR2;
    volatile uint32_t CCR;
    volatile uint32_t TRISE;
    volatile uint32_t FLTR;
} I2C_TypeDef;

/* ADC */
#define ADC_BASE              (APB2PERIPH_BASE + 0x2000UL)
#define ADC1                  ((ADC_TypeDef *) ADC_BASE)
#define ADC2                  ((ADC_TypeDef *) (ADC_BASE + 0x100UL))
#define ADC3                  ((ADC_TypeDef *) (ADC_BASE + 0x200UL))
#define ADC_COMMON            ((ADC_Common_TypeDef *) (ADC_BASE + 0x300UL))

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMPR1;
    volatile uint32_t SMPR2;
    volatile uint32_t JOFR1;
    volatile uint32_t JOFR2;
    volatile uint32_t JOFR3;
    volatile uint32_t JOFR4;
    volatile uint32_t HTR;
    volatile uint32_t LTR;
    volatile uint32_t SQR1;
    volatile uint32_t SQR2;
    volatile uint32_t SQR3;
    volatile uint32_t JSQR;
    volatile uint32_t JDR1;
    volatile uint32_t JDR2;
    volatile uint32_t JDR3;
    volatile uint32_t JDR4;
    volatile uint32_t DR;
} ADC_TypeDef;

typedef struct {
    volatile uint32_t CSR;
    volatile uint32_t CCR;
    volatile uint32_t CDR;
} ADC_Common_TypeDef;

/* DMA */
#define DMA1_BASE             (AHB1PERIPH_BASE + 0x6000UL)
#define DMA2_BASE             (AHB1PERIPH_BASE + 0x6400UL)

#define DMA1                  ((DMA_TypeDef *) DMA1_BASE)
#define DMA2                  ((DMA_TypeDef *) DMA2_BASE)

typedef struct {
    volatile uint32_t LISR;
    volatile uint32_t HISR;
    volatile uint32_t LIFCR;
    volatile uint32_t HIFCR;
    volatile uint32_t RESERVED0[14];
} DMA_TypeDef;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t NDTR;
    volatile uint32_t PAR;
    volatile uint32_t M0AR;
    volatile uint32_t M1AR;
    volatile uint32_t FCR;
} DMA_Stream_TypeDef;

#define DMA1_Stream0          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x010UL))
#define DMA1_Stream1          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x028UL))
#define DMA1_Stream2          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x040UL))
#define DMA1_Stream3          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x058UL))
#define DMA1_Stream4          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x070UL))
#define DMA1_Stream5          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x088UL))
#define DMA1_Stream6          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x0A0UL))
#define DMA1_Stream7          ((DMA_Stream_TypeDef *) (DMA1_BASE + 0x0B8UL))

#define DMA2_Stream0          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x010UL))
#define DMA2_Stream1          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x028UL))
#define DMA2_Stream2          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x040UL))
#define DMA2_Stream3          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x058UL))
#define DMA2_Stream4          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x070UL))
#define DMA2_Stream5          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x088UL))
#define DMA2_Stream6          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x0A0UL))
#define DMA2_Stream7          ((DMA_Stream_TypeDef *) (DMA2_BASE + 0x0B8UL))

/* EXTI */
#define EXTI_BASE             (APB2PERIPH_BASE + 0x3C00UL)
#define EXTI                  ((EXTI_TypeDef *) EXTI_BASE)

typedef struct {
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
} EXTI_TypeDef;

/* SYSCFG */
#define SYSCFG_BASE           (APB2PERIPH_BASE + 0x3800UL)
#define SYSCFG                ((SYSCFG_TypeDef *) SYSCFG_BASE)

typedef struct {
    volatile uint32_t MEMRMP;
    volatile uint32_t PMC;
    volatile uint32_t EXTICR[4];
    volatile uint32_t RESERVED[2];
    volatile uint32_t CMPCR;
} SYSCFG_TypeDef;

/* PWR */
#define PWR_BASE              (APB1PERIPH_BASE + 0x7000UL)
#define PWR                   ((PWR_TypeDef *) PWR_BASE)

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CSR;
} PWR_TypeDef;

#endif /* STM32F446xx_H */
