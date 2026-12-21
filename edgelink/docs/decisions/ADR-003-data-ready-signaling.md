# ADR-003: DATA_READY Level-Held GPIO Signaling

**Status**: Accepted  
**Date**: 2026-12-15  
**Deciders**: Project Team  
**References**: Protocol Specification, Hardware Interface Specification

## Context

The STM32 firmware must signal to the Raspberry Pi host when a response frame is ready in the transmit buffer. Options for this notification include:

1. Pulsed interrupt (short edge pulse)
2. Level-held GPIO signal
3. Polling (host continuously checks)
4. SPI status register read

## Decision

We will use **active-high level-held GPIO signaling** from STM32 PC7 to Raspberry Pi GPIO17.

## Rationale

### Level-Held vs Pulsed

1. **Interrupt Loss Prevention**: A level-held signal cannot be lost if the host is momentarily delayed. A short pulse could be missed if the host IRQ handler is delayed.

2. **Simplicity**: The host can check the level at any time, not tied to a specific edge transition.

3. **Debounce-Free**: No need for software debounce or edge detection timing constraints.

4. **SPI Slave Constraints**: In SPI slave mode, the STM32 cannot predict when the master will clock. A level signal allows the STM32 to prepare data in advance.

### GPIO vs Polling vs SPI Status

1. **No Polling Overhead**: Host uses IRQ for efficient waiting.

2. **Separation of Concerns**: Data ready is a notification mechanism, separate from the data transfer itself.

3. **Hardware Efficiency**: A single GPIO line provides signaling with minimal MCU resources.

4. **Extensibility**: Multiple devices could share the same SPI bus with different DATA_READY lines.

## Implementation

### STM32 Configuration (firmware)

```c
// PC7 as GPIO output for DATA_READY
#define DATA_READY_GPIO_PORT    GPIOA
#define DATA_READY_GPIO_PIN     LL_GPIO_PIN_7

void data_ready_init(void) {
    // Enable GPIOC clock
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_BIT_GPIOC);
    
    // Configure PC7 as output, push-pull, high speed
    LL_GPIO_SetPinMode(GPIOC, LL_GPIO_PIN_7, LL_GPIO_MODE_OUTPUT);
    LL_GPIO_SetPinOutputType(GPIOC, LL_GPIO_PIN_7, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinSpeed(GPIOC, LL_GPIO_PIN_7, LL_GPIO_SPEED_HIGH);
    
    // Deassert initially
    LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_7);
}

void data_ready_assert(void) {
    LL_GPIO_SetOutputPin(GPIOC, LL_GPIO_PIN_7);
}

void data_ready_deassert(void) {
    LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_7);
}
```

### Linux Driver Configuration

In Device Tree overlay (`edgelink-mcu.dtsi`):

```dts
data-ready-gpios = <&gpio 17 GPIO_ACTIVE_HIGH>;
interrupt-parent = <&gpio>;
interrupts = <17 IRQ_TYPE_LEVEL_HIGH>;
```

## Timing Semantics

The DATA_READY signal follows this protocol:

1. **Assertion**: STM32 asserts HIGH when valid frame staged in TX buffer
2. **Host Detection**: Pi sees level change (via IRQ or by polling)
3. **SPI Transfer**: Pi initiates 64-byte read
4. **ACK**: STM32 captures host request during/after transfer
5. **Deassertion**: STM32 deasserts LOW after frame consumed/ACKed

## Consequences

### Positive
- Reliable notification under all host load conditions
- No risk of missed interrupts
- Simple hardware design
- Works with existing Linux IRQ framework

### Negative
- Requires one GPIO pin from STM32 and one from Pi
- Need to ensure PC7 is not used as SPI alternate function

### Mitigations
- Document pin usage clearly in hardware specs
- Use STM32CubeMX to verify PC7 GPIO configuration

## Hardware Verification Required

Before production:
1. Verify PC7 on NUCLEO-F446RE is accessible and not used by other peripherals
2. Measure signal rise/fall times (should be < 100 ns for 10 MHz SPI)
3. Verify Pi GPIO17 IRQ handling for level-triggered interrupts

## Related Decisions

- ADR-004: SPI transaction pipeline model
- ADR-005: Protocol frame format
- ADR-007: Device Tree GPIO binding