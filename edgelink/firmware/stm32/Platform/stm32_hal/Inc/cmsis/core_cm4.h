/* Minimal CMSIS-Core (Cortex-M4) header for compilation */
#ifndef __CORE_CM4_H
#define __CORE_CM4_H

#include <stdint.h>

#define __CM4_REV                 0x0001U
#define __FPU_PRESENT             1U
#define __MPU_PRESENT             1U
#define __NVIC_PRIO_BITS          4U
#define __Vendor_SysTickConfig    0U

typedef enum IRQn {
    NonMaskableInt_IRQn      = -14,
    HardFault_IRQn           = -13,
    MemoryManagement_IRQn    = -12,
    BusFault_IRQn            = -11,
    UsageFault_IRQn          = -10,
    SVCall_IRQn              = -5,
    DebugMonitor_IRQn        = -4,
    PendSV_IRQn              = -2,
    SysTick_IRQn             = -1,
    WWDG_IRQn                = 0,
    PVD_IRQn                 = 1,
    TAMP_STAMP_IRQn          = 2,
    RTC_WKUP_IRQn            = 3,
    FLASH_IRQn               = 4,
    RCC_IRQn                 = 5,
    EXTI0_IRQn               = 6,
    EXTI1_IRQn               = 7,
    EXTI2_IRQn               = 8,
    EXTI3_IRQn               = 9,
    EXTI4_IRQn               = 10,
    DMA1_Stream0_IRQn        = 11,
    DMA1_Stream1_IRQn        = 12,
    DMA1_Stream2_IRQn        = 13,
    DMA1_Stream3_IRQn        = 14,
    DMA1_Stream4_IRQn        = 15,
    DMA1_Stream5_IRQn        = 16,
    DMA1_Stream6_IRQn        = 17,
    ADC_IRQn                 = 18,
    CAN1_TX_IRQn             = 19,
    CAN1_RX0_IRQn            = 20,
    CAN1_RX1_IRQn            = 21,
    CAN1_SCE_IRQn            = 22,
    EXTI9_5_IRQn             = 23,
    TIM1_BRK_TIM9_IRQn       = 24,
    TIM1_UP_TIM10_IRQn       = 25,
    TIM1_TRG_COM_TIM11_IRQn  = 26,
    TIM1_CC_IRQn             = 27,
    TIM2_IRQn                = 28,
    TIM3_IRQn                = 29,
    TIM4_IRQn                = 30,
    I2C1_EV_IRQn             = 31,
    I2C1_ER_IRQn             = 32,
    I2C2_EV_IRQn             = 33,
    I2C2_ER_IRQn             = 34,
    SPI1_IRQn                = 35,
    SPI2_IRQn                = 36,
    USART1_IRQn              = 37,
    USART2_IRQn              = 38,
    USART3_IRQn              = 39,
    EXTI15_10_IRQn           = 40,
    RTC_Alarm_IRQn           = 41,
    OTG_FS_IRQn              = 67,
    DMA1_Stream7_IRQn        = 47,
    DMA2_Stream0_IRQn        = 56,
    DMA2_Stream1_IRQn        = 57,
    DMA2_Stream2_IRQn        = 58,
    DMA2_Stream3_IRQn        = 59,
    DMA2_Stream4_IRQn        = 60,
    FPU_IRQn                 = 81,
    SPI3_IRQn                = 51,
    SAI1_IRQn                = 87,
    SAI2_IRQn                = 91,
    QUADSPI_IRQn             = 92,
    SPDIF_RX_IRQn            = 98,
    FMPI2C1_IRQn             = 95
} IRQn_Type;

/* Core registers */
#define SCB_BASE            0xE000E000UL
#define SysTick_BASE        0xE000E010UL
#define NVIC_BASE           0xE000E100UL
#define SCB                 ((SCB_Type *) SCB_BASE)
#define SysTick             ((SysTick_Type *) SysTick_BASE)
#define NVIC                ((NVIC_Type *) NVIC_BASE)

/* SCB */
typedef struct {
    volatile uint32_t CPUID;
    volatile uint32_t ICSR;
    volatile uint32_t VTOR;
    volatile uint32_t AIRCR;
    volatile uint32_t SCR;
    volatile uint32_t CCR;
    volatile uint8_t  SHP[12];
    volatile uint32_t SHCSR;
    volatile uint32_t CFSR;
    volatile uint32_t HFSR;
    volatile uint32_t DFSR;
    volatile uint32_t MMFAR;
    volatile uint32_t BFAR;
    volatile uint32_t AFSR;
    volatile uint32_t PFR[2];
    volatile uint32_t DFR;
    volatile uint32_t ADR;
    volatile uint32_t MMFR[4];
    volatile uint32_t ISAR[5];
    volatile uint32_t RESERVED0[5];
    volatile uint32_t CPACR;
} SCB_Type;

/* SysTick */
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Type;

/* SysTick register bits */
#define SysTick_CTRL_ENABLE_Msk         (1U << 0)
#define SysTick_CTRL_TICKINT_Msk        (1U << 1)
#define SysTick_CTRL_CLKSOURCE_Msk      (1U << 2)
#define SysTick_CTRL_COUNTFLAG_Msk      (1U << 16)

/* NVIC */
typedef struct {
    volatile uint32_t ISER[8];
    volatile uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];
    volatile uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];
    volatile uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];
    volatile uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];
    volatile uint32_t RESERVED4[56];
    volatile uint8_t  IP[240];
    volatile uint32_t RESERVED5[644];
    volatile uint32_t STIR;
} NVIC_Type;

/* Intrinsics */
#define __enable_irq()    __asm volatile ("cpsie i" : : : "memory")
#define __disable_irq()   __asm volatile ("cpsid i" : : : "memory")
#define __NOP()           __asm volatile ("nop")
#define __WFI()           __asm volatile ("wfi")
#define __WFE()           __asm volatile ("wfe")
#define __SEV()           __asm volatile ("sev")
#define __ISB()           __asm volatile ("isb" : : : "memory")
#define __DSB()           __asm volatile ("dsb" : : : "memory")
#define __DMB()           __asm volatile ("dmb" : : : "memory")

static inline uint32_t __get_PRIMASK(void) {
    uint32_t result;
    __asm volatile ("mrs %0, primask" : "=r" (result));
    return result;
}

static inline void __set_PRIMASK(uint32_t value) {
    __asm volatile ("msr primask, %0" : : "r" (value) : "memory");
}

static inline void NVIC_EnableIRQ(IRQn_Type IRQn) {
    if ((int32_t)IRQn >= 0) {
        NVIC->ISER[((uint32_t)IRQn) >> 5] = (uint32_t)(1UL << (((uint32_t)IRQn) & 0x1FUL));
    }
}

static inline void NVIC_DisableIRQ(IRQn_Type IRQn) {
    if ((int32_t)IRQn >= 0) {
        NVIC->ICER[((uint32_t)IRQn) >> 5] = (uint32_t)(1UL << (((uint32_t)IRQn) & 0x1FUL));
    }
}

static inline void NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority) {
    uint8_t encoded = (uint8_t)((priority << (8U - __NVIC_PRIO_BITS)) & 0xFFU);
    if ((int32_t)IRQn >= 0) {
        NVIC->IP[(uint32_t)IRQn] = encoded;
    } else {
        uint32_t shp_idx = (((uint32_t)IRQn) & 0xFU) - 4U;
        if (shp_idx < 12U) {
            SCB->SHP[shp_idx] = encoded;
        }
    }
}

#endif /* __CORE_CM4_H */
