/* Startup file for STM32F446xx */
.syntax unified
.cpu cortex-m4
.fpu fpv4-sp-d16
.thumb

.global _estack
.global Reset_Handler

/* External symbols */
.extern _sidata
.extern _sdata
.extern _edata
.extern _sbss
.extern _ebss
.extern _estack
.extern SystemInit
.extern main

.section .isr_vector,"a",%progbits
.balign 512
.type vector_table, %object
vector_table:
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    /* External interrupts, IRQn 0 through 98 (STM32F446). */
    .word WWDG_IRQHandler /* IRQ 0 */
    .word PVD_IRQHandler /* IRQ 1 */
    .word TAMP_STAMP_IRQHandler /* IRQ 2 */
    .word RTC_WKUP_IRQHandler /* IRQ 3 */
    .word FLASH_IRQHandler /* IRQ 4 */
    .word RCC_IRQHandler /* IRQ 5 */
    .word EXTI0_IRQHandler /* IRQ 6 */
    .word EXTI1_IRQHandler /* IRQ 7 */
    .word EXTI2_IRQHandler /* IRQ 8 */
    .word EXTI3_IRQHandler /* IRQ 9 */
    .word EXTI4_IRQHandler /* IRQ 10 */
    .word DMA1_Stream0_IRQHandler /* IRQ 11 */
    .word DMA1_Stream1_IRQHandler /* IRQ 12 */
    .word DMA1_Stream2_IRQHandler /* IRQ 13 */
    .word DMA1_Stream3_IRQHandler /* IRQ 14 */
    .word DMA1_Stream4_IRQHandler /* IRQ 15 */
    .word DMA1_Stream5_IRQHandler /* IRQ 16 */
    .word DMA1_Stream6_IRQHandler /* IRQ 17 */
    .word ADC_IRQHandler /* IRQ 18 */
    .word CAN1_TX_IRQHandler /* IRQ 19 */
    .word CAN1_RX0_IRQHandler /* IRQ 20 */
    .word CAN1_RX1_IRQHandler /* IRQ 21 */
    .word CAN1_SCE_IRQHandler /* IRQ 22 */
    .word EXTI9_5_IRQHandler /* IRQ 23 */
    .word TIM1_BRK_TIM9_IRQHandler /* IRQ 24 */
    .word TIM1_UP_TIM10_IRQHandler /* IRQ 25 */
    .word TIM1_TRG_COM_TIM11_IRQHandler /* IRQ 26 */
    .word TIM1_CC_IRQHandler /* IRQ 27 */
    .word TIM2_IRQHandler /* IRQ 28 */
    .word TIM3_IRQHandler /* IRQ 29 */
    .word TIM4_IRQHandler /* IRQ 30 */
    .word I2C1_EV_IRQHandler /* IRQ 31 */
    .word I2C1_ER_IRQHandler /* IRQ 32 */
    .word I2C2_EV_IRQHandler /* IRQ 33 */
    .word I2C2_ER_IRQHandler /* IRQ 34 */
    .word SPI1_IRQHandler /* IRQ 35 */
    .word SPI2_IRQHandler /* IRQ 36 */
    .word USART1_IRQHandler /* IRQ 37 */
    .word USART2_IRQHandler /* IRQ 38 */
    .word USART3_IRQHandler /* IRQ 39 */
    .word EXTI15_10_IRQHandler /* IRQ 40 */
    .word RTC_Alarm_IRQHandler /* IRQ 41 */
    .word 0 /* IRQ 42 */
    .word 0 /* IRQ 43 */
    .word 0 /* IRQ 44 */
    .word 0 /* IRQ 45 */
    .word 0 /* IRQ 46 */
    .word DMA1_Stream7_IRQHandler /* IRQ 47 */
    .word 0 /* IRQ 48 */
    .word 0 /* IRQ 49 */
    .word 0 /* IRQ 50 */
    .word SPI3_IRQHandler /* IRQ 51 */
    .word 0 /* IRQ 52 */
    .word 0 /* IRQ 53 */
    .word 0 /* IRQ 54 */
    .word 0 /* IRQ 55 */
    .word DMA2_Stream0_IRQHandler /* IRQ 56 */
    .word DMA2_Stream1_IRQHandler /* IRQ 57 */
    .word DMA2_Stream2_IRQHandler /* IRQ 58 */
    .word DMA2_Stream3_IRQHandler /* IRQ 59 */
    .word DMA2_Stream4_IRQHandler /* IRQ 60 */
    .word 0 /* IRQ 61 */
    .word 0 /* IRQ 62 */
    .word 0 /* IRQ 63 */
    .word 0 /* IRQ 64 */
    .word 0 /* IRQ 65 */
    .word 0 /* IRQ 66 */
    .word OTG_FS_IRQHandler /* IRQ 67 */
    .word 0 /* IRQ 68 */
    .word 0 /* IRQ 69 */
    .word 0 /* IRQ 70 */
    .word 0 /* IRQ 71 */
    .word 0 /* IRQ 72 */
    .word 0 /* IRQ 73 */
    .word 0 /* IRQ 74 */
    .word 0 /* IRQ 75 */
    .word 0 /* IRQ 76 */
    .word 0 /* IRQ 77 */
    .word 0 /* IRQ 78 */
    .word 0 /* IRQ 79 */
    .word 0 /* IRQ 80 */
    .word FPU_IRQHandler /* IRQ 81 */
    .word 0 /* IRQ 82 */
    .word 0 /* IRQ 83 */
    .word 0 /* IRQ 84 */
    .word 0 /* IRQ 85 */
    .word 0 /* IRQ 86 */
    .word SAI1_IRQHandler /* IRQ 87 */
    .word 0 /* IRQ 88 */
    .word 0 /* IRQ 89 */
    .word 0 /* IRQ 90 */
    .word SAI2_IRQHandler /* IRQ 91 */
    .word QUADSPI_IRQHandler /* IRQ 92 */
    .word 0 /* IRQ 93 */
    .word 0 /* IRQ 94 */
    .word FMPI2C1_IRQHandler /* IRQ 95 */
    .word 0 /* IRQ 96 */
    .word 0 /* IRQ 97 */
    .word SPDIF_RX_IRQHandler /* IRQ 98 */
.section .text.Reset_Handler
.weak Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
    /* Copy .data from Flash to RAM */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
    cmp r1, r2
    bcs.n copy_data_done
copy_data_loop:
    ldr r3, [r0], #4
    str r3, [r1], #4
    cmp r1, r2
    blo.n copy_data_loop
copy_data_done:

    /* Zero .bss */
    ldr r0, =_sbss
    ldr r1, =_ebss
    cmp r0, r1
    bcs.n zero_bss_done
zero_bss_loop:
    movs r2, #0
    str r2, [r0], #4
    cmp r0, r1
    blo.n zero_bss_loop
zero_bss_done:

    /* Call SystemInit (clock setup) */
    bl SystemInit

    /* Call main */
    bl main

    /* Infinite loop if main returns */
    b .

.size Reset_Handler, .-Reset_Handler

/* Default weak handlers */
.weak NMI_Handler
.weak HardFault_Handler
.weak MemManage_Handler
.weak BusFault_Handler
.weak UsageFault_Handler
.weak SVC_Handler
.weak DebugMon_Handler
.weak PendSV_Handler
.weak SysTick_Handler

/* ... (all other IRQ handlers as weak aliases to Default_Handler) */

.macro DEFAULT_HANDLER name
.weak \name
.type \name, %function
\name:
    b .
.size \name, .-\name
.endm

DEFAULT_HANDLER NMI_Handler
DEFAULT_HANDLER HardFault_Handler
DEFAULT_HANDLER MemManage_Handler
DEFAULT_HANDLER BusFault_Handler
DEFAULT_HANDLER UsageFault_Handler
DEFAULT_HANDLER SVC_Handler
DEFAULT_HANDLER DebugMon_Handler
DEFAULT_HANDLER PendSV_Handler
DEFAULT_HANDLER SysTick_Handler
DEFAULT_HANDLER WWDG_IRQHandler
DEFAULT_HANDLER PVD_IRQHandler
DEFAULT_HANDLER TAMP_STAMP_IRQHandler
DEFAULT_HANDLER RTC_WKUP_IRQHandler
DEFAULT_HANDLER FLASH_IRQHandler
DEFAULT_HANDLER RCC_IRQHandler
DEFAULT_HANDLER EXTI0_IRQHandler
DEFAULT_HANDLER EXTI1_IRQHandler
DEFAULT_HANDLER EXTI2_IRQHandler
DEFAULT_HANDLER EXTI3_IRQHandler
DEFAULT_HANDLER EXTI4_IRQHandler
DEFAULT_HANDLER DMA1_Stream0_IRQHandler
DEFAULT_HANDLER DMA1_Stream1_IRQHandler
DEFAULT_HANDLER DMA1_Stream2_IRQHandler
DEFAULT_HANDLER DMA1_Stream3_IRQHandler
DEFAULT_HANDLER DMA1_Stream4_IRQHandler
DEFAULT_HANDLER DMA1_Stream5_IRQHandler
DEFAULT_HANDLER DMA1_Stream6_IRQHandler
DEFAULT_HANDLER ADC_IRQHandler
DEFAULT_HANDLER CAN1_TX_IRQHandler
DEFAULT_HANDLER CAN1_RX0_IRQHandler
DEFAULT_HANDLER CAN1_RX1_IRQHandler
DEFAULT_HANDLER CAN1_SCE_IRQHandler
DEFAULT_HANDLER EXTI9_5_IRQHandler
DEFAULT_HANDLER TIM1_BRK_TIM9_IRQHandler
DEFAULT_HANDLER TIM1_UP_TIM10_IRQHandler
DEFAULT_HANDLER TIM1_TRG_COM_TIM11_IRQHandler
DEFAULT_HANDLER TIM1_CC_IRQHandler
DEFAULT_HANDLER TIM2_IRQHandler
DEFAULT_HANDLER TIM3_IRQHandler
DEFAULT_HANDLER TIM4_IRQHandler
DEFAULT_HANDLER I2C1_EV_IRQHandler
DEFAULT_HANDLER I2C1_ER_IRQHandler
DEFAULT_HANDLER I2C2_EV_IRQHandler
DEFAULT_HANDLER I2C2_ER_IRQHandler
DEFAULT_HANDLER SPI1_IRQHandler
DEFAULT_HANDLER SPI2_IRQHandler
DEFAULT_HANDLER USART1_IRQHandler
DEFAULT_HANDLER USART2_IRQHandler
DEFAULT_HANDLER USART3_IRQHandler
DEFAULT_HANDLER EXTI15_10_IRQHandler
DEFAULT_HANDLER RTC_Alarm_IRQHandler
DEFAULT_HANDLER OTG_FS_IRQHandler
DEFAULT_HANDLER DMA1_Stream7_IRQHandler
DEFAULT_HANDLER DMA2_Stream0_IRQHandler
DEFAULT_HANDLER DMA2_Stream1_IRQHandler
DEFAULT_HANDLER DMA2_Stream2_IRQHandler
DEFAULT_HANDLER DMA2_Stream3_IRQHandler
DEFAULT_HANDLER DMA2_Stream4_IRQHandler
DEFAULT_HANDLER FPU_IRQHandler
DEFAULT_HANDLER SPI3_IRQHandler
DEFAULT_HANDLER SAI1_IRQHandler
DEFAULT_HANDLER SAI2_IRQHandler
DEFAULT_HANDLER QUADSPI_IRQHandler
DEFAULT_HANDLER SPDIF_RX_IRQHandler
DEFAULT_HANDLER FMPI2C1_IRQHandler
