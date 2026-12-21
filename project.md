# EdgeLink: STM32-to-Linux Embedded Device Platform

## Flagship Embedded Firmware, Linux Kernel, and Hardware Verification Project Plan

**Document type:** Product-style project specification, learning roadmap, implementation plan, and verification plan  
**Target duration:** 24 weeks  
**Study availability:** 20–25 hours per week  
**Primary career targets:** Embedded Software Engineer, Firmware Engineer, Embedded Linux Developer, Linux Peripheral Driver Developer, Firmware Verification Engineer  
**Primary hardware:** ST NUCLEO-F446RE (STM32F446RET6) and Raspberry Pi 4  
**Primary languages:** C and Python  
**Secondary technologies:** Linux kernel APIs, FreeRTOS, SPI, I2C, GPIO, Device Tree, systemd, TCP/IP, MQTT, Yocto/BitBake  
**Project status:** Proposed baseline; implementation has not started  
**Research snapshot:** 30 November 2026

> **Important:** This is a portfolio project designed to demonstrate disciplined engineering practices and practical skills. It is not equivalent to a commercial production platform, a production-certified kernel driver, or several years of specialist GPU/PCIe/PHY development. All resume claims must reflect features actually implemented, tested, and measured.

---

# 1. Executive Summary

## 1.1 Project concept

Build an integrated embedded platform in which an STM32 microcontroller acquires physical sensor data and provides a low-level control interface, while a Raspberry Pi 4 runs Linux and manages the STM32 through a custom SPI protocol and a Linux kernel SPI protocol driver.

The system will contain:

1. **STM32 firmware written in C** for sensor acquisition, peripheral control, event handling, telemetry buffering, diagnostics, and real-time scheduling.
2. **A framed SPI communication protocol** between the STM32 and Raspberry Pi, including versioning, sequence numbers, payload length, error detection, and recovery behavior.
3. **A Linux kernel SPI protocol driver** that binds to the STM32 peripheral through Device Tree, handles a data-ready GPIO interrupt, moves data over SPI, validates frames, buffers telemetry, and exposes a userspace API.
4. **A Linux userspace management daemon written in C** that configures the device, reads telemetry, monitors health, and forwards data over a network interface.
5. **A Python/pytest hardware-in-the-loop (HIL) test framework** that validates the complete firmware, driver, and host application against physical hardware.
6. **Optional embedded Linux packaging** using a Yocto layer and BitBake recipes, taking advantage of existing BitBake experience.

The project should feel like a small device-management subsystem found in networking, storage, compute, or industrial embedded products—not a basic sensor dashboard.

## 1.2 Why this project

A standalone STM32 sensor application demonstrates microcontroller fundamentals but does not show much Linux or platform integration. A standalone Raspberry Pi kernel module demonstrates some Linux APIs but does not prove that the developer understands firmware or the hardware protocol.

EdgeLink combines both sides of the hardware/software boundary. It creates evidence for:

- Embedded C and memory-aware firmware design.
- ARM Cortex-M microcontroller architecture.
- Peripheral drivers and hardware interfaces.
- Interrupts, DMA, timers, and real-time scheduling.
- FreeRTOS tasks and synchronization.
- SPI master/target integration across two platforms.
- Linux kernel driver architecture and Device Tree.
- Kernel buffering, locking, wait queues, and userspace interfaces.
- Linux process, file-descriptor, and networking APIs.
- Build integration and reproducibility.
- Requirements-driven verification, fault injection, regression automation, and performance measurement.

## 1.3 Intended portfolio result

At completion, another engineer should be able to:

1. Understand the use case and system architecture from the README and diagrams.
2. Identify the hardware, wiring, firmware, protocol, driver, daemon, and test framework responsibilities.
3. Build and flash the STM32 firmware using documented commands or the documented IDE workflow.
4. Build the Linux kernel driver against a documented Raspberry Pi kernel environment.
5. Enable the Device Tree configuration and verify driver binding.
6. Load or package the userspace daemon and run it as a service.
7. Exchange commands and telemetry between the STM32 and Linux host.
8. Run unit, integration, and physical HIL tests.
9. Reproduce a failure using a recorded test ID and configuration.
10. Review measured throughput, latency, error counts, and recovery behavior.
11. Understand the project's known limitations and future extensions.

---

# 2. Career Target and Job-Market Reverse Engineering

## 2.1 Resume positioning

There will be three distinct resumes:

| Resume | Target positioning | Main evidence |
|---|---|---|
| Current resume | Software Developer / 5G O-RAN Software | Existing Dell and Nokia experience, C++, embedded Linux exposure, Python automation, CI/CD, telecom test infrastructure |
| ASIC resume | ASIC Design Verification Engineer | APB-controlled AXI4-Stream packet buffer, SystemVerilog, reference model, scoreboard, SVA, constrained-random testing, coverage, UVM, Python regression |
| Embedded resume | Embedded Software / Firmware / Embedded Linux Engineer | Existing C++ Radio Unit software and embedded Linux experience plus EdgeLink firmware, STM32, RTOS, Linux kernel driver, system integration, and HIL validation |

EdgeLink must remain technically distinct from the ASIC packet-buffer project. The ASIC project demonstrates RTL design and verification; EdgeLink demonstrates processor firmware, peripheral interfaces, operating-system integration, and physical hardware validation.

## 2.2 Existing experience to leverage

The provided resume identifies the following relevant experience:

- Developed C++ CLI software for 5G O-RAN O-RU Common and InR modules.
- Implemented logging, system monitoring, inter-module communication, Safe Mode initialization, and shutdown validation.
- Refactored CMake configurations and built/debugged binaries and images using CMake and BitBake for custom Embedded Linux root filesystems.
- Diagnosed defects using GDB backtraces, core dumps, and CI logs.
- Led CI/CD pipeline triage and worked across software regressions and lab-related failures.
- Developed long-duration stability, reboot, Safe Mode, and factory-reset tests.
- Built Python, Groovy, Robot Framework, and Jenkins-based verification infrastructure.
- Reviewed O-RAN M-Plane and 3GPP specifications and developed test strategies across unit, module, integration, end-to-end, and conformance testing.
- Commissioned physical end-to-end test setups integrating signal generators, spectrum analyzers, RF switches, DU emulators, and Radio Units.
- Developed infrastructure monitoring, triage, and release-reporting automation.

**Portfolio strategy:** Do not duplicate the Python automation and CI/CD achievements already present in the resume. Use Python for HIL and regression, but make the new evidence primarily about embedded C, hardware interfaces, Linux device drivers, RTOS, and the boundary between hardware and software.

## 2.3 Skills observed in public job descriptions

The following is a synthesis of public job descriptions reviewed on 30 November 2026. Job postings change, and the requirements below are role-specific examples rather than universal requirements for every job at each company.

| Company / posting family | Publicly listed themes relevant to EdgeLink | What EdgeLink can demonstrate |
|---|---|---|
| Ciena — Embedded Software Engineer, Ottawa | Embedded C/C++ on Linux and RTOS; ASIC/FPGA hardware interfaces on SoCs; requirements through architecture, implementation, testing, and delivery; Linux kernel and userspace drivers; interrupts, synchronization, IPC; Ethernet/TCP/IP; Yocto as a nice-to-have | C firmware, FreeRTOS, Linux SPI driver, userspace daemon, concurrency, protocol design, telemetry networking, requirements and verification artifacts |
| Ciena — Embedded Software Developer, New Grad, Ottawa | C/C++ and Python; embedded networking products; unit, integration, and system tests; debugging; Git; JTAG/GDB; Linux, RTOS, drivers, board validation, SPI/I2C/UART/GPIO as nice-to-haves | Firmware development, Python automation, physical system tests, peripheral drivers, GDB-based debugging, Git, and technical documentation |
| Ciena — low-level embedded software postings | Linux kernel components, packages, utilities, build systems, board bring-up, C programming, kernel-space software | Driver binding, Device Tree, kernel module development, board-level integration, and optional Yocto packaging |
| NVIDIA — Chips System Software | Chip-specific kernel drivers and embedded software; Linux kernel development; core OS enablement; chip/platform bring-up; pre-silicon and silicon automation | A small-scale, hardware/software enablement project with driver, firmware, and automation boundaries; not a substitute for GPU/SoC production experience |
| NVIDIA — system software / firmware application postings | Linux internals and driver architecture; board bring-up; SPI/I2C/I3C/PCIe/SMBus-style interfaces; Device Tree; C/C++; Python/Bash | Linux driver fundamentals, Device Tree, SPI, hardware bring-up, and host-side tooling |
| AMD — Embedded Linux kernel driver postings | Linux modules, scheduler and memory-management concepts, IPC, DMA/IOMMU, interrupt/event handling, PCIe drivers, Ethernet, system debugging | Kernel module and interrupt fundamentals, synchronization, memory-aware design, peripheral I/O, and system debugging; PCIe/IOMMU remain future specializations |
| Marvell — Linux/firmware and PCIe driver postings | C programming; Linux PCI/PCIe and network subsystems; NVMe; DMA engines; MSI/MSI-X; kernel compatibility; driver debugging; Git and code review; embedded firmware | C firmware, Linux driver model, SPI, IRQ handling, buffers, reproducible builds, automated validation; PCIe/NVMe/CXL are future specializations |

### Important scope distinction

Some NVIDIA, AMD, and Marvell roles are senior or highly specialized positions. Requirements such as GPU driver development, PCIe Gen6, CXL, SR-IOV, IOMMU, MSI-X, SerDes, NVLink, or production silicon bring-up are not realistically demonstrated by an STM32/Raspberry Pi project alone.

The best immediate target roles are:

- Embedded Software Developer / Engineer.
- Firmware Developer / Engineer.
- Embedded Linux Developer.
- Linux Peripheral Driver Developer (entry-to-intermediate scope).
- Firmware Validation / Embedded Software Test Engineer.
- Platform Software / Board Bring-up Engineer.

For specialist kernel, GPU, PCIe, PHY, or high-speed networking roles, EdgeLink should be followed by targeted subsystem work and open-source contributions.

## 2.4 Job-market source links

Review these postings again before applying; requisitions may close or change:

- Ciena, Embedded Software Engineer, Ottawa, requisition R031266: https://ciena.wd5.myworkdayjobs.com/fr-CA/Careers/job/Embedded-software-engineer_R031266
- Ciena, Embedded Software Engineer — New Grad, Ottawa, requisition R032175: https://ciena.wd5.myworkdayjobs.com/en-US/Careers/job/Ottawa/Embedded-Software-Engineer---New-Grad_R032175
- Ciena, Embedded Software Developer — New Grad, Ottawa, requisition R032147: https://ciena.wd5.myworkdayjobs.com/en-US/Careers/job/Ottawa/Embedded-Software-Developer---New-Grad_R032147
- Ciena, Embedded Software Developer, requisition R031481: https://ciena.wd5.myworkdayjobs.com/careers/job/Embedded-Software-Developer--New-Grad-_R031481
- NVIDIA, Senior Software Engineer — Chips System Software, requisition JR2023525: https://nvidia.wd5.myworkdayjobs.com/nvidiaexternalcareersite/job/us-ca-santa-clara/senior-software-engineer--chips-system-software_jr2023525
- NVIDIA, Senior Firmware Application Engineer — System Software, requisition JR2019587: https://nvidia.wd5.myworkdayjobs.com/en-US/NVIDIAExternalCareerSite/job/Senior-Firmware-Application-Engineer---System-Software_JR2019587
- NVIDIA, System Software Engineer — CUDA Chips, requisition JR2026249: https://nvidia.wd5.myworkdayjobs.com/nvidiaexternalcareersite/job/US-CA-Santa-Clara/System-Software-Engineer---CUDA-Chips_JR2026249-1
- NVIDIA, Data Center GPU Compute Diagnostics, requisition JR2028394: https://nvidia.wd5.myworkdayjobs.com/en-US/nvidiaExternalCareerSite/job/US-NC-Durham/System-Software-Engineer---Data-Center-GPU-Compute-Diagnostics_JR2028394
- AMD, Embedded Linux kernel device driver development engineer, job 91875: https://careers.amd.com/careers-home/jobs/91875?lang=en-us
- AMD, GPU Interconnects and Ethernet software development engineer, job 92605: https://careers.amd.com/careers-home/jobs/92605?lang=en-us
- Marvell, Senior/Staff PCIe Driver / Linux Kernel Driver Development, requisition 2600935: https://marvell.wd1.myworkdayjobs.com/en-US/MarvellCareers/job/Senior-Staff-Engineer--Firmware-Development_2600935

---

# 3. Product Definition

## 3.1 Product name

**EdgeLink — STM32-to-Linux Embedded Device Platform**

## 3.2 Product description

EdgeLink is a small hardware-management platform for an embedded device. An STM32 microcontroller samples sensor inputs and maintains local real-time state. A Raspberry Pi 4 runs Linux and communicates with the microcontroller through SPI. The host driver exposes a stable kernel/userspace interface. A userspace daemon manages the device and forwards telemetry to a monitoring process.

This mimics a common pattern in network appliances, storage devices, compute platforms, industrial controllers, and system-management subsystems: a low-level controller provides status and control to a more capable Linux host.

## 3.3 Primary use cases

1. **Telemetry acquisition:** Linux receives periodically sampled sensor information from the microcontroller.
2. **Device configuration:** Linux sends configuration commands such as sampling interval or operating mode.
3. **Health monitoring:** The MCU reports initialization state, sensor status, communication counters, uptime, and error flags.
4. **Fault detection:** The system detects malformed frames, sequence gaps, timeouts, sensor errors, buffer overflow, and MCU resets.
5. **Recovery:** The Linux host and MCU recover from bounded communication interruptions without silent data corruption.
6. **Automated validation:** A Python test framework exercises normal, boundary, and fault conditions on physical hardware.

## 3.4 Non-goals for Version 1

The initial project will **not** attempt to implement:

- A general-purpose Linux SPI controller driver.
- A custom Linux bus framework.
- A production-grade industrial safety controller.
- A high-availability redundant system.
- A production-certified or safety-certified firmware platform.
- A commercial-grade secure boot chain.
- PCIe, NVMe, DMA/IOMMU, GPU, CXL, or Ethernet PHY drivers.
- A custom Linux distribution from scratch before the driver works on a standard Raspberry Pi OS kernel.
- Multi-node distributed control.
- Hard real-time guarantees from Linux userspace.
- An elaborate dashboard before the firmware/driver path is reliable.

These exclusions prevent scope creep. Add one extension only after the core platform has a reliable, testable release.

---

# 4. Hardware and Platform Baseline

## 4.1 Available hardware

| Item | Status | Intended role |
|---|---|---|
| Raspberry Pi 4 | Already owned | Linux host, SPI controller/master, networking, daemon, HIL endpoint |
| ST NUCLEO-F446RE | Ordered; board model identified from the product listing | STM32F446RET6 firmware, SPI2 target, sensor acquisition, real-time control |
| BME280-class I2C sensor | Optional purchase | Environmental telemetry and I2C driver integration |
| Accelerometer module | Optional extension | Motion/vibration telemetry and interrupt-driven sensor events |
| Breadboard and jumper wires | Check inventory | Low-voltage prototyping and interconnects |
| Logic analyzer | Optional | Observe SPI timing, chip select, data-ready signaling, and protocol transfers |

No Arduino or ESP32 is required for this project. The STM32 Nucleo plus Raspberry Pi 4 is sufficient if the exact Nucleo MCU supports the needed SPI target mode and the board exposes suitable pins.

## 4.2 Confirmed board: ST NUCLEO-F446RE

The Amazon product URL identifies the ordered board as **NUCLEO-F446RE**. ST identifies the fitted MCU as **STM32F446RET6**. This removes the generic-board uncertainty from the initial plan, but the physical board revision and solder-bridge configuration must still be checked when it arrives.

### MCU capability baseline

| Attribute | Confirmed device baseline | Project relevance |
|---|---|---|
| MCU | STM32F446RET6 | Exact MCU family and part to target in STM32CubeIDE/CubeMX |
| CPU | Arm Cortex-M4 with single-precision FPU and DSP instructions | C firmware, exception handling, timing, fixed-point/floating-point trade-offs |
| Maximum CPU frequency | Up to 180 MHz | Ample headroom for sensor acquisition, protocol framing, and RTOS tasks; actual clock tree must be configured and measured |
| Flash | 512 KB | Firmware image and constant data budget |
| SRAM | Up to 128 KB | RTOS task stacks, queues, protocol buffers, and sensor state; budget explicitly |
| ADC | Three 12-bit ADCs on the MCU family | Optional analog acquisition; pin availability is package/board dependent |
| DMA | General-purpose DMA with 16 streams and FIFO/burst support on the MCU family | Candidate for SPI and ADC data movement; exact stream/channel/request mapping must be checked in the reference manual/CubeMX |
| Timers | General-purpose and advanced timers, including 32-bit timers | Periodic sensor sampling and timing measurements |
| Serial peripherals | SPI, I2C, USART/UART and other interfaces | SPI2 host link, I2C sensor, USART2 diagnostics |
| Debug/programming | On-board ST-LINK/V2-1 on the Nucleo-64 board | Flashing, SWD debugging, and virtual COM port support |
| Expansion | Arduino Uno V3 and ST Morpho headers | Sensor wiring and SPI2 pin access |

The MCU-family feature maximum is not the same as a guarantee that every alternate function is brought out or available on every header. Use the NUCLEO-F446RE board manual and the STM32F446xC/E datasheet for final pin and electrical checks.

### Board features relevant to EdgeLink

- Nucleo-64 MB1136 board family.
- On-board ST-LINK/V2-1 debugger/programmer.
- Virtual COM port path through USART2 in the default solder-bridge configuration.
- Arduino Uno V3 connectors and ST Morpho headers.
- User LED LD2 is connected to PA5 / Arduino D13 on this board. **Do not use PA5 as the selected SPI clock pin for this project**, because that would share the SPI clock net with the on-board LED load.
- User button B1 is connected to PC13; it can be used as an optional local event input, but is not required for the first release.

### Selected MCU peripheral allocation

Use this as the initial pin allocation, then confirm it in STM32CubeMX and against the exact PCB revision before wiring:

| Function | STM32 signal | Nucleo connector location | Purpose / notes |
|---|---|---|---|
| SPI2 NSS | PB12 / SPI2_NSS | CN10 pin 16 (ST Morpho) | Pi SPI0 CE0; use hardware NSS input if selected SPI2 configuration supports the intended slave behavior |
| SPI2 SCK | PB13 / SPI2_SCK | CN10 pin 30 (ST Morpho) | Pi SPI0 SCLK |
| SPI2 MISO | PB14 / SPI2_MISO | CN10 pin 28 (ST Morpho) | STM32-to-Pi data direction |
| SPI2 MOSI | PB15 / SPI2_MOSI | CN10 pin 26 (ST Morpho) | Pi-to-STM32 data direction |
| DATA_READY | PC7 / GPIO output | CN10 pin 19 (ST Morpho); also Arduino D9 | Level-held event indication to Raspberry Pi GPIO17; PC7 is used as GPIO, not as an alternate SPI2 clock pin |
| I2C1 SCL | PB8 / I2C1_SCL | CN10 pin 3 (ST Morpho) | BME280-class sensor clock |
| I2C1 SDA | PB9 / I2C1_SDA | CN10 pin 5 (ST Morpho) | BME280-class sensor data |
| Debug UART TX/RX | PA2 / PA3, USART2 | Routed to on-board ST-LINK VCP by default | UART console over the Nucleo USB connection; check SB13/SB14/SB62/SB63 before changing routing |
| User LED | PA5 / D13 | Arduino header | Reserve for board status/LED experiments; not used for SPI2 |
| User button | PC13 | On-board push-button | Optional test event input |
| Ground | GND | CN10 ground pin or another documented Nucleo GND pin | Common reference with Pi |

### Why SPI2 is selected instead of SPI1

SPI1 is available on familiar Arduino pins PA5/PA6/PA7, but PA5 is also connected to the NUCLEO-F446RE user LED LD2. To avoid loading the selected SPI clock signal with the user-LED circuit, EdgeLink Version 1 uses the SPI2 signals on PB12/PB13/PB14/PB15, which are available on the ST Morpho CN10 connector. The STM32F446 datasheet lists these alternate functions. The board manual provides the corresponding Morpho connector positions.

### Board bring-up checks still required

When the board arrives:

1. Read the MCU marking and confirm STM32F446RET6.
2. Record the MB1136 PCB revision from the board marking.
3. Photograph the top and bottom of the board and record the default jumper/solder-bridge state before changing anything.
4. Confirm the ST-LINK connection and virtual COM port.
5. Confirm SPI2 pins in CubeMX: PB12 NSS, PB13 SCK, PB14 MISO, PB15 MOSI. Select SPI2 target/slave mode and verify the required alternate-function mapping.
6. Confirm PC7 is configured as a GPIO output for DATA_READY and is not assigned to SPI2_SCK.
7. Confirm I2C1 PB8/PB9 for the chosen sensor.
8. Confirm DMA request/stream mapping for SPI2 and any ADC use in the STM32F446 reference manual and CubeMX. Do not guess DMA stream/channel assignments.
9. Confirm the Nucleo I/O voltage and any board power jumper settings before connecting to the Pi.
10. Save the final CubeMX `.ioc` file and pin-allocation table in the repository.

**Decision gate:** The board supports the intended SPI2 signal set at the MCU level and exposes the signals on the Morpho connector. The initial architecture remains Raspberry Pi as SPI controller/master and STM32 as SPI peripheral/target. Validate the chosen SPI2 target configuration and DMA behavior with a small physical transfer before implementing the complete protocol. If a hardware or driver limitation appears, document it and revise the interface deliberately rather than silently changing pins.

## 4.3 Electrical and wiring rules

- Confirm the voltage and electrical characteristics of every board pin from its official manual and MCU datasheet before wiring.
- Raspberry Pi GPIO uses 3.3 V logic and is not 5 V tolerant. Never apply 5 V to a Pi GPIO input.
- The STM32F446 family supports a 1.7–3.6 V application supply/I/O range; configure and verify the Nucleo board I/O level and use compatible 3.3 V signaling for the direct Pi connection.
- Establish a common ground between the Pi and Nucleo when using direct logic-level signals.
- Verify SPI signal direction carefully: Raspberry Pi MOSI to STM32 MOSI/SDI, Raspberry Pi MISO to STM32 MISO/SDO, SCLK to SCLK, and chip select to NSS/CS, subject to board pin labels and the selected peripheral configuration.
- Connect the MCU data-ready signal to a Pi GPIO input only after verifying electrical levels and polarity.
- Do not connect a 5 V sensor or module output directly to a 3.3 V Pi input.
- Start with a conservative SPI clock frequency. Increase it only after measuring signal integrity and confirming the MCU, board routing, wiring, and Linux controller support.
- Keep the interconnect short during initial bring-up.
- Document the pin mapping and wiring with a table and photograph.

### Initial Raspberry Pi 4 ↔ NUCLEO-F446RE wiring proposal

This is the planned SPI0-to-SPI2 wiring, based on the Raspberry Pi 4 40-pin header and the NUCLEO-F446RE Morpho connector. Verify all pin labels on the physical boards before connecting.

| Raspberry Pi 4 physical pin | Raspberry Pi signal | Connect to NUCLEO-F446RE | Direction from Pi perspective |
|---:|---|---|---|
| 19 | GPIO10 / SPI0_MOSI | PB15 / SPI2_MOSI, CN10 pin 26 | Pi → STM32 |
| 21 | GPIO9 / SPI0_MISO | PB14 / SPI2_MISO, CN10 pin 28 | STM32 → Pi |
| 23 | GPIO11 / SPI0_SCLK | PB13 / SPI2_SCK, CN10 pin 30 | Pi → STM32 |
| 24 | GPIO8 / SPI0_CE0_N | PB12 / SPI2_NSS, CN10 pin 16 | Pi → STM32 |
| 11 | GPIO17 (DATA_READY input) | PC7 / GPIO output, CN10 pin 19 | STM32 → Pi |
| 6 | GND | Nucleo GND, for example CN10 GND pin 20 | Common reference |

Optional I2C sensor wiring on the Nucleo side:

| NUCLEO-F446RE signal | Morpho location | Sensor signal |
|---|---|---|
| PB8 / I2C1_SCL | CN10 pin 3 | SCL |
| PB9 / I2C1_SDA | CN10 pin 5 | SDA |
| 3V3 | Documented Nucleo 3V3 pin | Sensor VCC only if the sensor module permits 3.3 V |
| GND | Documented Nucleo GND pin | Sensor GND |

**Bring-up order:** First connect GND and verify board power independently. Then connect SCLK, MOSI, MISO, and CE0 with the boards powered down. Add DATA_READY only after confirming its polarity and pin direction. Begin at a low SPI clock. Use a logic analyzer or oscilloscope if available. Do not power the Raspberry Pi from the Nucleo or connect the Pi 5 V rail to a GPIO signal.

## 4.4 Suggested sensor baseline

Use one I2C sensor first, such as a BME280-compatible module, if it is electrically compatible with the selected Nucleo board.

Suggested measurements:

- Temperature.
- Relative humidity.
- Pressure (if supported by the selected sensor module).

An accelerometer is a stretch extension. It can add event/interrupt-driven sampling, but it is not required for the first end-to-end system.

## 4.5 Platform software

### STM32 side

- STM32CubeIDE or a compatible STM32Cube toolchain.
- STM32CubeMX-generated initialization where useful, with generated code reviewed and understood.
- Arm GNU Toolchain or the toolchain supported by the selected STM32 environment.
- ST-LINK for flashing and debugging.
- STM32 HAL/LL initially; use direct register access for selected learning experiments only when the reference manual supports it.
- FreeRTOS after the bare-metal peripheral path is stable.

### Raspberry Pi side

- Raspberry Pi OS 64-bit or another documented Linux distribution supported by the chosen kernel workflow.
- Kernel headers/source matching the running kernel for out-of-tree module development.
- GCC, Make, CMake as appropriate, Git, GDB, and Python 3.
- Kernel build environment for compiling the driver.
- Device Tree overlay workflow supported by the selected OS/kernel.
- systemd for the userspace daemon.

### Verification side

- pytest.
- pyserial only if UART is also used for a debug console.
- Python standard library for serial-independent parsing, result aggregation, and process orchestration.
- A test-report format such as JUnit XML plus JSON summaries.
- Optional logic analyzer software.

## 4.6 Recommended additional purchases

The NUCLEO-F446RE model is identified. Before purchasing sensors or wiring accessories, confirm the exact board revision, chosen I2C pins, sensor supply range, and logic-level compatibility.

| Item | Priority | Reason |
|---|---|---|
| Breadboard and jumper wires | High if not already owned | Basic circuit prototyping |
| Compatible I2C sensor module | High | Creates a physical data source |
| Logic analyzer | Optional but useful | Helps debug SPI timing and protocol behavior |
| Accelerometer | Optional | Adds event-driven sensor behavior |
| External power supply | Not needed initially | Begin with board-approved USB power and avoid unnecessary power complexity |
| Arduino/ESP32 | Not needed | Would duplicate hardware capability for this project's goals |

---

# 5. System Architecture

## 5.1 High-level data path

```text
+--------------------------------------------------------------+
|                         PHYSICAL INPUTS                       |
|                 I2C sensor / ADC / GPIO inputs                 |
+------------------------------+-------------------------------+
                               |
                               v
+--------------------------------------------------------------+
|                        STM32 NUCLEO                           |
|                                                              |
|  +-------------------+       +-----------------------------+ |
|  | Sensor Drivers    |------>| Acquisition / Processing     | |
|  | I2C / ADC / GPIO  |       | Timers / DMA / State Machine | |
|  +-------------------+       +--------------+--------------+ |
|                                            |                  |
|                               +------------v-------------+    |
|                               | FreeRTOS Tasks / Queues  |    |
|                               | Health / Event Counters  |    |
|                               +------------+-------------+    |
|                                            |                  |
|                               +------------v-------------+    |
|                               | Protocol / SPI Target    |    |
|                               | Frame buffers / CRC      |    |
|                               +------------+-------------+    |
+--------------------------------------------|-----------------+
                                             | SPI + DATA_READY
                                             |
                                             v
+--------------------------------------------------------------+
|                       RASPBERRY PI 4                          |
|                                                              |
|  +-----------------------+     +---------------------------+  |
|  | Linux SPI Controller  |---->| EdgeLink SPI Protocol     |  |
|  | (existing kernel)     |     | Driver                    |  |
|  +-----------------------+     +-------------+-------------+  |
|                                            |                  |
|                                +-----------v------------+     |
|                                | Kernel RX/TX Buffers   |     |
|                                | IRQ / Wait Queue       |     |
|                                | Locks / Statistics     |     |
|                                +-----------+------------+     |
|                                            |                  |
|                                +-----------v------------+     |
|                                | /dev/edgelink0         |     |
|                                | read/write/poll/ioctl  |     |
|                                +-----------+------------+     |
|                                            |                  |
|                                +-----------v------------+     |
|                                | C Userspace Daemon     |     |
|                                | systemd / configuration|     |
|                                +-----------+------------+     |
+--------------------------------------------|-----------------+
                                             |
                                             v
+--------------------------------------------------------------+
|              TELEMETRY / TEST / MONITORING                    |
|           TCP/IP or MQTT / Python / pytest / reports          |
+--------------------------------------------------------------+
```

## 5.2 Responsibility boundaries

| Component | Owns | Must not own |
|---|---|---|
| Sensor driver on STM32 | Sensor-specific I2C/ADC operations and sensor errors | Network transport or Linux data structures |
| Acquisition module | Sampling timing, conversion, validation, timestamping | SPI framing details beyond handing off typed records |
| Firmware application | Device state, configuration, health counters, scheduling | Pi-specific kernel API |
| SPI protocol module | Frame encoding/decoding, CRC, sequence and message types | Sensor-specific acquisition policy |
| Linux SPI protocol driver | SPI transactions, IRQ event handling, frame validation, kernel queues, userspace ABI | Sensor algorithms or dashboard logic |
| C daemon | Device lifecycle, configuration, telemetry forwarding, service-level recovery | Direct register-level MCU access |
| Python HIL framework | Test orchestration, stimulus, assertions, reports, failure capture | Production protocol behavior hidden from tests |

## 5.3 Design principles

1. Keep hardware access behind driver interfaces.
2. Keep the wire protocol independent of STM32 HAL and Linux kernel structures.
3. Use fixed-width integer types in protocol definitions.
4. Define byte order explicitly.
5. Do not use compiler-dependent C struct layout as the wire format.
6. Do not share mutable buffers between tasks without an ownership or synchronization rule.
7. Do not perform sleepable SPI transfers in a hard interrupt handler.
8. Do not let one sensor failure crash the entire firmware application.
9. Make error counters and recovery state observable.
10. Test malformed and unexpected inputs, not only nominal traffic.
11. Keep the core project small enough to complete; treat extensions as optional.
12. Measure performance before claiming performance improvements.

---

# 6. Functional Requirements

Requirements should receive stable IDs. Every requirement should map to one or more implementation modules and verification cases.

## 6.1 STM32 firmware requirements

| ID | Requirement | Verification evidence |
|---|---|---|
| FW-001 | MCU initializes required clocks and configured peripherals | Startup test, logs, register/peripheral inspection |
| FW-002 | Firmware reports a defined startup/ready state only after required initialization succeeds | Boot test and state observation |
| FW-003 | Firmware periodically samples the configured sensor(s) | Sample-count and timestamp tests |
| FW-004 | Sensor measurements are validated before publication | Boundary and invalid-data tests |
| FW-005 | Sensor communication failures are detected and counted | Sensor disconnect/fault test |
| FW-006 | Firmware exposes a device status record | Protocol query test |
| FW-007 | Firmware supports documented configuration commands | Command tests and readback |
| FW-008 | Firmware uses a bounded queue/buffer for telemetry | Queue boundary and overflow tests |
| FW-009 | Firmware records acquisition, protocol, and sensor error counters | Counter tests |
| FW-010 | Firmware maintains a defined watchdog policy | Fault/recovery test |
| FW-011 | Firmware does not block high-priority acquisition indefinitely on host communication | Timing and queue-pressure tests |
| FW-012 | Firmware handles invalid protocol frames without applying the command | CRC/length/version tests |
| FW-013 | Firmware reports its protocol and firmware versions | Version query test |
| FW-014 | Firmware reset returns it to a known documented state | Reset test |

## 6.2 SPI protocol requirements

| ID | Requirement | Verification evidence |
|---|---|---|
| PROTO-001 | All wire frames have a fixed documented size in Version 1 | Parser and byte-level tests |
| PROTO-002 | Frame magic and protocol version are checked | Bad magic/version tests |
| PROTO-003 | Message type is checked against supported values | Unsupported message tests |
| PROTO-004 | Payload length cannot exceed the defined maximum | Boundary tests |
| PROTO-005 | CRC is checked before payload is acted upon | CRC corruption tests |
| PROTO-006 | Sequence numbers allow duplicate/gap detection | Reorder/duplicate tests |
| PROTO-007 | Reserved fields have documented required values | Reserved-field tests |
| PROTO-008 | Host and device have documented full-duplex/pipeline semantics | Protocol conformance tests |
| PROTO-009 | Host can detect stale, malformed, or missing responses | Timeout and stale-response tests |
| PROTO-010 | Protocol version mismatch produces a defined error | Version mismatch test |

## 6.3 Linux driver requirements

| ID | Requirement | Verification evidence |
|---|---|---|
| LDRV-001 | Driver matches the device using a documented Device Tree compatible string | Binding and probe test |
| LDRV-002 | Driver validates SPI configuration and transfer status | Probe/transfer tests |
| LDRV-003 | Driver requests and handles the data-ready interrupt through Linux IRQ APIs | Interrupt integration test |
| LDRV-004 | Hard IRQ handler performs no sleepable SPI operation | Code review and design inspection |
| LDRV-005 | Driver validates frames before exposing data to userspace | Malformed-frame tests |
| LDRV-006 | Driver buffers received records using a bounded queue | Full/empty boundary tests |
| LDRV-007 | Userspace can block waiting for telemetry | `poll()` integration test |
| LDRV-008 | Userspace can use nonblocking read behavior | `O_NONBLOCK` test |
| LDRV-009 | Driver supports documented command writes | Write/command test |
| LDRV-010 | Driver exposes useful status and error counters | ABI/sysfs or ioctl readback tests |
| LDRV-011 | Driver handles missing or resetting MCU without kernel crash | Disconnect/reset test |
| LDRV-012 | Driver releases all resources on probe failure and remove | Failure-path review and unload test |
| LDRV-013 | Shared state is protected by suitable kernel synchronization primitives | Concurrency review and stress test |
| LDRV-014 | Driver reports meaningful errors and does not silently drop data | Error-path tests |
| LDRV-015 | Driver builds against a documented kernel version/configuration | Reproducible build test |

## 6.4 Userspace requirements

| ID | Requirement | Verification evidence |
|---|---|---|
| USR-001 | Daemon opens the documented device node | Startup test |
| USR-002 | Daemon detects missing device and reports a useful error | Missing-device test |
| USR-003 | Daemon reads telemetry using the documented ABI | Integration test |
| USR-004 | Daemon sends configuration commands | Command/readback test |
| USR-005 | Daemon handles signals and exits cleanly | Shutdown test |
| USR-006 | Daemon reconnects or reopens device after recoverable failure | Recovery test |
| USR-007 | Daemon logs version, status, and errors | Log review |
| USR-008 | Daemon forwards telemetry over a documented network interface | Network integration test |
| USR-009 | Daemon runs under systemd with explicit service dependencies/restart policy | Service lifecycle test |

## 6.5 Verification and release requirements

| ID | Requirement | Verification evidence |
|---|---|---|
| VER-001 | Firmware logic has host-runnable unit tests where practical | Unit-test report |
| VER-002 | Protocol encode/decode logic has deterministic tests | Protocol test report |
| VER-003 | Suitable kernel logic has KUnit tests | KUnit results |
| VER-004 | Physical tests can run from a clean documented command | HIL smoke run |
| VER-005 | Failures preserve logs and configuration | Failure artifact review |
| VER-006 | Tests identify device and firmware versions | Test report metadata |
| VER-007 | Fault-injection tests cover malformed frames and communication loss | Fault matrix |
| VER-008 | Long-duration test records duration, counts, and errors | Stability report |
| VER-009 | Build and test status is available in CI | CI run |
| VER-010 | Every requirement has at least one planned verification method | Traceability review |

---

# 7. Operating Modes and State Machines

## 7.1 Firmware state machine

Proposed high-level state machine:

```text
             +----------------+
             |    RESET       |
             +-------+--------+
                     |
                     v
             +----------------+
             | INITIALIZING   |
             +-------+--------+
                     |
          init OK    |    init failed
             +-------+--------+
             |                |
             v                v
      +-------------+   +-------------+
      |    READY    |   | DEGRADED    |
      +------+------+   +------+------+ 
             |                 |
             | start           | recovery / retry
             v                 |
      +-------------+          |
      |  RUNNING    |<---------+
      +------+------+ 
             |
       recoverable fault
             v
      +-------------+
      |  DEGRADED   |
      +------+------+ 
             |
       unrecoverable / watchdog
             v
      +-------------+
      |    RESET    |
      +-------------+
```

The exact transitions and recovery rules must be frozen in the firmware design document. For example, a sensor failure may place one sensor in an unavailable state while the communication service remains available; it should not automatically force the whole device into a fatal state.

## 7.2 Host driver state model

The Linux driver should track a small state set such as:

- `UNINITIALIZED`
- `PROBED`
- `ONLINE`
- `RECOVERING`
- `OFFLINE`
- `REMOVING`

State transitions must be protected against races between the IRQ thread/work item, userspace operations, and device removal.

## 7.3 Device health model

Expose a compact status record containing, at minimum:

- Firmware version.
- Protocol version.
- Device state.
- Uptime or boot counter.
- Sensor validity/status flags.
- Last successful host communication sequence.
- Firmware receive/transmit counters.
- CRC errors.
- Invalid command count.
- Sensor communication errors.
- Telemetry queue overrun count.
- Reset/recovery count.

Do not expose internal memory addresses or compiler-specific structures as a public interface.

---

# 8. SPI Protocol Design Baseline

This is a proposed Version 1 baseline. Freeze the final values after checking the selected STM32 SPI peripheral's target-mode capabilities and timing behavior.

## 8.1 Roles

- Raspberry Pi 4: SPI0 controller/master.
- NUCLEO-F446RE / STM32F446RET6: SPI2 peripheral/target/slave using PB12/PB13/PB14/PB15.
- Raspberry Pi generates SCLK and chip select.
- STM32 prepares transmit data before the Pi clocks a transaction.
- A separate data-ready GPIO indicates that a response or telemetry frame is queued and ready for host retrieval.

The Linux kernel SPI subsystem is designed around the Linux controller/master side talking to SPI peripheral devices through protocol drivers. It does not mean the Raspberry Pi driver will implement an SPI controller or a Linux SPI slave. The STM32 is the peripheral on this bus.

## 8.2 Transaction model

SPI is full duplex: the host transmits bytes and receives bytes during the same clock cycles. A command sent by the host cannot generally be interpreted by the STM32 and also produce a newly calculated response in the same already-started transfer unless the protocol explicitly pipelines or precomputes that response.

Use a documented **pipelined transaction model**:

1. The STM32 prepares a fixed-length response frame in a transmit buffer before asserting DATA_READY.
2. The Raspberry Pi observes DATA_READY and initiates one fixed-size SPI exchange.
3. During that exchange, the Pi transmits a request frame and receives the response frame already staged by the STM32.
4. The STM32 captures and validates the host request after the exchange completes.
5. The STM32 prepares the corresponding acknowledgement/result for a later exchange.
6. The device asserts DATA_READY while one or more response/telemetry frames are pending.
7. The host sequence number allows a response to be matched to the request that caused it.

This makes the one-exchange pipeline latency explicit. The host API must not pretend an immediate response is available when the wire protocol delivers it on a subsequent transaction.

### Alternative if the chosen STM32 target implementation needs it

If the chosen SPI target peripheral, DMA configuration, or firmware complexity makes the above model unreliable, simplify Version 1 to a two-stage request/reply protocol:

- Stage A: host writes one request frame.
- STM32 validates it and stages a response.
- DATA_READY signals that the response is ready.
- Stage B: host clocks a response frame using a read/poll request.

Document whichever model is implemented. Do not mix the two models in the same software version.

## 8.3 Fixed frame size

Proposed frame size: **64 bytes**.

A fixed-size frame makes early SPI DMA configuration and parsing predictable. Payload length defines the meaningful portion of the payload; unused payload and reserved bytes must be zeroed.

| Offset | Size | Field | Description |
|---:|---:|---|---|
| 0 | 2 | `magic` | Constant bytes `0x45 0x4C` (`EL`) |
| 2 | 1 | `version` | Protocol major version; Version 1 = `0x01` |
| 3 | 1 | `message_type` | Request, response, telemetry, event, or error |
| 4 | 2 | `sequence` | Unsigned 16-bit sequence number, little-endian |
| 6 | 2 | `payload_length` | Number of payload bytes, little-endian; 0–48 |
| 8 | 1 | `flags` | Message flags; undefined bits must be zero |
| 9 | 1 | `reserved0` | Must be zero in Version 1 |
| 10 | 48 | `payload` | Message-specific payload; unused bytes zero-filled |
| 58 | 4 | `reserved1` | Must be zero in Version 1 |
| 62 | 2 | `crc16` | CRC-16 over bytes 0–61, stored little-endian |

**Endianness:** All multi-byte protocol fields use little-endian byte order in Version 1. The protocol parser must encode/decode fields explicitly; do not cast the received byte array to a packed C structure and assume layout.

## 8.4 CRC definition

Proposed CRC: CRC-16/CCITT-FALSE.

- Width: 16 bits.
- Polynomial: `0x1021`.
- Initial value: `0xFFFF`.
- Reflected input: false.
- Reflected output: false.
- Final XOR: `0x0000`.
- Coverage: frame bytes 0 through 61 inclusive.
- Storage: bytes 62–63, little-endian.

Implement the same test vectors in C and Python. The CRC implementation must be independently unit-tested using known test vectors before integrating it with the hardware transfer.

## 8.5 Message types

Proposed initial message type assignments:

| Value | Name | Direction / purpose |
|---:|---|---|
| `0x01` | `HOST_NOP` | Host poll/no operation; allows device response/telemetry to be clocked out |
| `0x02` | `GET_STATUS` | Host requests current device status |
| `0x03` | `SET_CONFIG` | Host updates supported configuration fields |
| `0x04` | `GET_CONFIG` | Host requests current configuration |
| `0x05` | `ACK` | Device acknowledges a request |
| `0x06` | `NACK` | Device rejects a request with an error code |
| `0x07` | `TELEMETRY` | Device sensor/status telemetry |
| `0x08` | `EVENT` | Device asynchronous event |
| `0x09` | `ERROR_STATUS` | Device error counters and status |
| `0x0A` | `PING` | Host liveness/round-trip check |
| `0x0B` | `PONG` | Device liveness response |

Freeze the final assignments in `docs/protocol_spec.md` before firmware and driver implementation.

## 8.6 Sequence number rules

- Sequence numbers are 16-bit unsigned values.
- Define whether a sequence number is allocated by the sender or host; recommended: each sender maintains its own transmit sequence space.
- Increment for each newly transmitted logical message.
- Document wraparound behavior.
- Detect duplicate messages and gaps without assuming that every gap is necessarily a fatal error.
- Match acknowledgements to command sequence numbers.
- Record stale, duplicate, and out-of-order counters.

## 8.7 Data-ready signaling

The STM32 asserts DATA_READY when a complete transmit frame is staged and safe for the host to clock out.

Recommended behavior:

- Use a level-held signal rather than a short pulse, so an interrupt is not lost if the host is delayed.
- Deassert only after the corresponding pending frame(s) have been consumed/acknowledged according to the protocol.
- Define electrical polarity in the hardware document and Device Tree.
- Ensure that the firmware has already prepared the SPI transmit buffer before asserting DATA_READY.
- Ensure that a new frame cannot overwrite a buffer currently being shifted by SPI DMA.
- Use explicit buffer ownership or double-buffering/ping-pong buffering.

The exact edge/level IRQ configuration depends on the selected GPIO wiring and Linux Device Tree configuration. It must be validated on the actual Pi kernel.

## 8.8 Protocol parser behavior

The parser must reject, count, and safely recover from:

- Wrong magic.
- Unsupported protocol version.
- Unknown message type.
- Payload length larger than 48.
- Invalid CRC.
- Nonzero reserved fields where zero is required.
- Invalid command payload length.
- Invalid configuration value.
- Duplicate command sequence where the command is not idempotent.

For commands that change configuration, define whether retries are safe and how duplicates are handled. Prefer idempotent set-to-value commands over toggle commands.

---

# 9. STM32 Firmware Architecture

## 9.1 Firmware modules

Proposed structure:

```text
firmware/stm32/
  Core/
    Inc/
    Src/
  App/
    include/
    src/
  Drivers/
    sensor_if/
    bme280/
    adc/
    gpio/
    spi_protocol/
    uart_log/
  Platform/
    stm32_hal/
    board_config/
  RTOS/
    tasks/
    queues/
  Tests/
    unit/
    host/
```

Adapt this layout to the generated STM32Cube project without fighting the vendor toolchain. Keep application logic, protocol logic, and sensor logic separate from generated initialization wherever practical.

## 9.2 C skills to learn in context

| Concept | Where it appears in the project |
|---|---|
| Fixed-width integers | Protocol fields, counters, ADC values |
| Pointers and pointer ownership | Sensor buffers, SPI DMA buffers, message queues |
| `const` | Lookup tables, immutable configuration, input buffers |
| `volatile` | Hardware registers and carefully selected state modified by ISR/hardware; not a general thread-safety mechanism |
| `static` | File-local module state and functions |
| Structs/enums | Sensor records, device state, protocol message types |
| Bitwise operations | Status flags, register fields, masks |
| Memory layout/alignment | DMA buffers and MCU memory constraints |
| Function pointers | Optional driver interfaces or callbacks |
| Linker map | Flash/SRAM footprint and section placement |
| Stack sizing | Main stack and FreeRTOS task stacks |
| Undefined behavior | Avoiding invalid pointer arithmetic, races, uninitialized values, and out-of-bounds access |

## 9.3 Bare-metal-first development sequence

Do not begin with FreeRTOS. Build and validate the hardware path in manageable layers:

1. Build and flash a known-good LED/UART image.
2. Confirm debugger connection and breakpoints.
3. Configure one GPIO input/output.
4. Read one I2C sensor using a blocking/polling path.
5. Add a periodic timer trigger.
6. Add ADC acquisition if the selected board/peripheral and external input are suitable.
7. Add an interrupt-driven event path.
8. Add DMA where supported and justified.
9. Implement ring buffers and a state machine.
10. Extract hardware-independent parsing and state logic into host-testable C modules.
11. Only then introduce FreeRTOS.

## 9.4 Peripheral design

### GPIO

- Device-ready/status LED or status pin.
- Button or digital input for a simple event.
- DATA_READY output to the Raspberry Pi.
- Validate pin configuration and pull state.

### I2C

- Sensor discovery and identity check.
- Sensor initialization and configuration.
- Measurement readout.
- Timeout and error recovery.
- Sensor unavailable state.

### ADC (optional baseline extension)

- Select a safe, supported analog input.
- Document reference voltage and conversion resolution.
- Validate conversion range.
- Use periodic sampling or timer-triggered conversion.
- Add DMA only where it teaches a measurable design benefit.

### Timers

- Use a hardware timer or RTOS periodic mechanism for regular acquisition.
- Distinguish timer tick from wall-clock time.
- Record missed/late samples if timing is important.

### UART diagnostics

- Provide boot logs and error counters.
- Keep logs bounded and avoid blocking high-priority paths on slow output.
- Do not allow verbose debug printing to change measured real-time behavior without recording that limitation.

### SPI target/peripheral mode

- Configure peripheral mode and NSS handling according to the MCU reference manual.
- Use fixed-size transfer buffers for Version 1.
- Prepare transmit data before DATA_READY.
- Capture host requests and process them after the transfer completes.
- Use DMA if supported and justified by the selected MCU peripheral.
- Verify chip-select framing, clock polarity/phase, bit order, word size, and timing on real hardware.

## 9.5 FreeRTOS task model

Proposed tasks (exact priorities and rates are to be selected after timing measurements):

| Task | Responsibility | Scheduling model |
|---|---|---|
| `sensor_task` | Acquire/validate sensor data | Periodic |
| `processing_task` | Convert readings, update device status and counters | Queue/event driven |
| `protocol_task` | Process captured host requests and prepare response frames | Event driven |
| `diagnostic_task` | Update diagnostic state and optional periodic health report | Periodic |
| `communication_task` | Coordinate SPI DMA completion and buffer state if not managed entirely through interrupts | Event driven |

Design rules:

- Keep ISRs short.
- Use FreeRTOS `FromISR` APIs only from appropriate ISR context.
- Do not call blocking RTOS APIs from an ISR.
- Do not share mutable data without clear ownership or synchronization.
- Avoid unnecessary mutexes in time-critical paths.
- Use queue lengths and stack sizes based on measured load.
- Record task stack high-water marks where supported.
- Define watchdog feeding policy so a hung task cannot be hidden by an unrelated task continuously feeding the watchdog.

## 9.6 Firmware error handling

Use defined error codes and state transitions. Avoid infinite retry loops without timeouts.

Minimum error classes:

- Sensor initialization failure.
- Sensor read timeout.
- Invalid sensor data.
- ADC range/format error.
- SPI transfer/DMA error.
- Protocol CRC error.
- Protocol version/length error.
- Host command validation error.
- Telemetry queue full.
- Watchdog reset/recovery.

---

# 10. Linux Kernel Driver Architecture

## 10.1 Driver type

Implement a Linux **SPI protocol driver** (`struct spi_driver`) for the STM32 peripheral. Do not implement a new SPI controller driver: the Raspberry Pi already has a platform SPI controller driver.

The protocol driver should bind to the `spi_device` instantiated from Device Tree.

## 10.2 Development stages

### Stage A: Validate the wire protocol from userspace

Temporarily use an existing userspace SPI interface such as `spidev` where supported by the selected Pi kernel configuration.

Purpose:

- Verify pin wiring.
- Verify SPI mode and clock rate.
- Confirm 64-byte transaction framing.
- Confirm data-ready behavior.
- Validate CRC and sequence handling.
- Capture a known-good exchange for regression tests.

This is a bring-up stage only. Do not leave the same peripheral bound simultaneously to `spidev` and the custom protocol driver.

### Stage B: First kernel module

- Build a trivial out-of-tree module against the exact target kernel build/header tree.
- Load/unload it.
- Confirm `dmesg` messages.
- Record the kernel release and config.

### Stage C: SPI protocol driver

Implement:

- `struct spi_driver` registration.
- `of_match_table` with a project-specific compatible string.
- `probe()` and `remove()`.
- SPI mode, word size, speed, and transfer setup.
- Resource allocation and cleanup.
- Basic request/response transaction.

Use a compatible string such as `openai,edgelink-mcu` only as a placeholder in early drafts; replace it with a neutral project-owned string such as `example,edgelink-mcu` before publishing and ensure it matches the final Device Tree binding. Do not imply that a vendor approved this string.

### Stage D: DATA_READY IRQ

- Obtain the GPIO/IRQ through firmware description and standard kernel APIs.
- Use a hard IRQ handler only to acknowledge/schedule work or wake the threaded handler.
- Perform sleepable SPI operations in threaded interrupt or workqueue context, not hard IRQ context.
- Define IRQ trigger type and polarity in Device Tree and validate with hardware.
- Use an appropriate bounded retry/timeout strategy.

### Stage E: Kernel buffering

- Validate the full frame before placing it in the receive queue.
- Use an appropriate bounded kernel queue (for example, `kfifo`) or a carefully reviewed custom ring buffer.
- Define what happens when the queue is full: drop newest, drop oldest, apply backpressure through protocol, or stop polling. Version 1 should pick one explicit policy and expose a drop counter.
- Keep buffer operations protected with the appropriate locking/atomic context design.

### Stage F: Userspace ABI

For Version 1, prefer a simple misc device or another appropriate character-device registration pattern rather than adding unnecessary device-number management complexity.

Proposed node:

```text
/dev/edgelink0
```

Proposed API:

| Operation | Purpose |
|---|---|
| `open()` | Open the EdgeLink device |
| `read()` | Read one or more complete telemetry/event records |
| `write()` | Submit one validated command record |
| `poll()` | Wait until telemetry/status data is available or device state changes |
| `ioctl()` | Get/set a small number of versioned configuration/status items if needed |

ABI rules:

- Define fixed-width fields (`__u8`, `__u16`, `__u32`, `__u64`) in UAPI headers where appropriate.
- Define structure size/version rules.
- Do not expose kernel pointers.
- Do not expose internal kernel structure layouts.
- Define behavior for short reads/writes.
- Define `O_NONBLOCK` behavior.
- Return standard negative error codes from kernel operations.
- Document whether one read returns one record or a byte stream; recommend one-record boundaries for Version 1.
- Document behavior after device removal.

Do not add a sysfs attribute for every statistic. Use sysfs for simple device attributes and a coherent device API for transaction records and command operations. Avoid inventing a large ioctl interface where `read`, `write`, and `poll` are sufficient.

## 10.3 Kernel concurrency model

Potential execution contexts:

- Hard IRQ context.
- Threaded IRQ or workqueue context.
- Userspace `read()`/`write()`/`poll()` context.
- Device removal/probe context.

The driver design must document which context owns each buffer and which locks protect shared state.

Review:

- Mutex versus spinlock choice.
- Wait queue wake-up ordering.
- Race between IRQ work and remove.
- Race between multiple readers/writers.
- Queue empty/full transitions.
- State changes while userspace is blocked.
- Device reset while a transfer is in progress.

Do not choose synchronization primitives by habit. Choose them according to whether the calling context can sleep and document the reasoning.

## 10.4 Driver cleanup and error handling

- Every successful resource acquisition has a clear cleanup path.
- Probe failure at every stage must unwind correctly.
- Remove must prevent new work from being queued and wait for in-flight work to finish before releasing state.
- IRQ must be disabled/released correctly.
- Buffers and device objects must be released exactly once.
- SPI failures must be counted and surfaced.
- No user-supplied length may exceed the fixed protocol size.
- No malformed frame may be copied into userspace as valid telemetry.

## 10.5 Kernel testing

Use KUnit for testable kernel-side logic where practical:

- CRC implementation.
- Frame parser.
- Sequence validation.
- Queue boundary behavior.
- Command validation.
- Status conversion.

Some logic may be better extracted into a small portable C library for unit testing with a host compiler. Keep the kernel glue thin and test the reusable logic independently.

---

# 11. Linux Userspace Daemon and Network Interface

## 11.1 Daemon responsibilities

A small C daemon will:

1. Open `/dev/edgelink0`.
2. Read complete telemetry/event records.
3. Monitor driver/device state.
4. Send configuration commands.
5. Handle `EINTR`, `EAGAIN`, `POLLERR`, `POLLHUP`, and device removal as appropriate.
6. Record structured logs.
7. Expose telemetry to a separate network publisher.
8. Shut down cleanly on service stop.

## 11.2 Process architecture

Keep the first daemon simple. A single event loop using `poll()` is sufficient unless measurements justify threads.

Potential modules:

```text
userspace/daemon/
  include/
    edgelink_device.h
    edgelink_config.h
    edgelink_log.h
  src/
    main.c
    device_io.c
    command_handler.c
    telemetry.c
    config.c
    logging.c
    network_publisher.c
```

## 11.3 Networking

Choose one network transport for Version 1:

- **TCP:** Good for explicit connection handling and learning socket APIs.
- **MQTT:** Good for telemetry publication and integration with a small monitoring tool.

Do not implement both initially. A clean TCP client/server demonstration is enough to show sockets and reconnection. MQTT can be a later extension.

Network requirements:

- Reconnect after temporary network loss.
- Bound network buffers.
- Do not block the device-reading path indefinitely on network I/O.
- Log dropped/queued telemetry.
- Include device ID, firmware version, protocol version, sequence, and timestamp in messages.
- Make network publication failure independent from local acquisition.

## 11.4 systemd service

Provide a unit file that:

- Starts after required device/filesystem/network dependencies where appropriate.
- Runs with the least privileges reasonably possible.
- Defines restart behavior intentionally.
- Writes to the journal or a documented log destination.
- Stops cleanly.
- Does not busy-loop when `/dev/edgelink0` is unavailable.

---

# 12. Verification Strategy

Verification is continuous, not a final-week activity.

## 12.1 Verification layers

| Layer | Target | Tool / method |
|---|---|---|
| Static checks | C and kernel code quality | Compiler warnings, clang-tidy where practical, checkpatch for kernel-style review, sparse where available |
| Firmware unit tests | Protocol and hardware-independent logic | Host compiler, Unity or a lightweight C test harness |
| Firmware on-target tests | Actual STM32 peripheral and firmware behavior | UART test console, debug probe, HIL |
| Protocol tests | Frame encode/decode and error handling | C tests plus independent Python reference implementation |
| Kernel logic tests | Frame parser, queue, status logic | KUnit and/or portable unit tests |
| Driver integration tests | SPI driver and device node | Raspberry Pi with STM32 attached |
| Userspace integration tests | Daemon and device API | pytest invoking CLI or device-facing API |
| HIL system tests | Full hardware and software stack | Python/pytest controlling the physical setup |
| Reliability tests | Long-running operation and recovery | Automated soak tests, logs, counters, resource monitoring |

## 12.2 Test framework architecture

```text
pytest runner
   |
   +-- fixture: platform discovery
   +-- fixture: firmware version / host kernel version
   +-- fixture: log collection
   +-- fixture: daemon control
   +-- fixture: device reset control
   |
   +-- test_boot_and_probe.py
   +-- test_protocol.py
   +-- test_telemetry.py
   +-- test_commands.py
   +-- test_driver_recovery.py
   +-- test_sensor_faults.py
   +-- test_stress.py
   +-- test_soak.py
   |
   +-- results (JUnit XML + JSON + logs)
```

The HIL framework should capture:

- Test ID and description.
- Board model and MCU part number.
- Firmware commit/hash and version.
- Raspberry Pi model and OS/kernel release.
- Driver version/build identifier.
- Protocol version.
- Test configuration and timeouts.
- Start/end timestamps.
- Result and failure reason.
- Relevant dmesg/journal/firmware logs.
- Counter snapshots before and after the test.

## 12.3 Firmware unit-test cases

- Ring buffer empty/full behavior.
- Wraparound.
- Push and pop boundaries.
- Overflow policy.
- CRC known vectors.
- Frame encode/decode round trip.
- Invalid magic/version/type.
- Payload length 0 and maximum length.
- Oversized payload rejection.
- Configuration range checks.
- Sequence wraparound.
- Duplicate command handling.
- Device state transitions.

## 12.4 Driver test cases

- Driver loads successfully.
- Driver fails gracefully if device is absent.
- Device Tree match occurs.
- SPI configuration is accepted.
- DATA_READY triggers a bounded read transaction.
- Valid frame enters RX queue.
- Invalid CRC is rejected and counted.
- Invalid length is rejected.
- Queue empty `read()` blocks as specified.
- Nonblocking `read()` returns expected result when empty.
- `poll()` signals readiness.
- Queue full policy is obeyed and counted.
- Device reset is detected.
- Driver can recover after MCU reset.
- Driver removal does not leave pending work or cause a crash.
- Multiple readers/writers behave according to the documented policy.

## 12.5 HIL functional test matrix

| Test ID | Scenario | Stimulus | Expected result |
|---|---|---|---|
| HIL-001 | Cold boot | Power/boot both boards in documented order | Device reaches online state |
| HIL-002 | Firmware version | Query status | Correct version reported |
| HIL-003 | Sensor acquisition | Read telemetry repeatedly | Values and status fields are well-formed |
| HIL-004 | Configuration write | Set valid sampling/config value | ACK and readback match |
| HIL-005 | Invalid configuration | Send out-of-range setting | NACK; previous valid config preserved |
| HIL-006 | CRC corruption | Send invalid CRC frame using protocol test mode | Frame rejected; error counter increments |
| HIL-007 | Invalid message type | Send unsupported type | Defined error response; no unintended state change |
| HIL-008 | Oversized payload | Attempt payload length > maximum | Rejected before out-of-bounds access |
| HIL-009 | Sequence duplicate | Replay same sequence | Duplicate policy is followed |
| HIL-010 | Sequence gap | Skip a sequence number | Gap detected and counted |
| HIL-011 | DATA_READY behavior | Cause telemetry/event pending | Host receives event without relying on a short pulse |
| HIL-012 | Sensor unavailable | Disconnect or disable sensor according to safe test setup | Sensor fault reported; system remains controlled |
| HIL-013 | MCU reset | Reset MCU while host is running | Driver detects/reinitializes according to spec |
| HIL-014 | Host daemon restart | Stop/start daemon | Driver remains stable; daemon resumes operation |
| HIL-015 | Host reboot | Reboot Raspberry Pi | Driver and daemon return to online state |
| HIL-016 | SPI transfer error | Use a controlled test hook or interrupt transfer path | Error counted; bounded retry/recovery |
| HIL-017 | RX buffer full | Stop userspace consumption while generating telemetry | Documented overflow policy and counter |
| HIL-018 | Network outage | Disable network path without stopping local acquisition | Local device operation continues; network reconnects |
| HIL-019 | Long-duration run | Run telemetry for a defined duration | Counters and logs show no unexplained failures |
| HIL-020 | Repeated start/stop | Restart service and device repeatedly | No resource leak or stuck state observed |

## 12.6 Fault injection approach

Fault injection should be deterministic and bounded. Prefer software hooks and controlled test modes over physically damaging or unsafe electrical conditions.

Examples:

- Corrupt selected protocol bytes in a host test tool.
- Force an invalid CRC in a test-only firmware build.
- Simulate sensor read failure in a mockable sensor layer.
- Delay response preparation in a test mode.
- Suppress a telemetry event for a bounded interval.
- Stop the daemon while the device continues to acquire data.
- Reset the MCU through a supported reset mechanism.
- Fill the kernel/user queues by pausing consumption.

Every fault-injection test should document:

- Fault being introduced.
- How it is introduced.
- Expected detection point.
- Expected counter/error code.
- Expected recovery behavior.
- How normal operation is restored.

## 12.7 Reliability / soak testing

Create at least one repeatable soak test. The duration should increase only after shorter tests pass.

Record:

- Total frames sent and received.
- Valid frames.
- CRC failures.
- Sequence gaps/duplicates.
- SPI errors/timeouts.
- Firmware queue overruns.
- Kernel queue drops.
- Sensor errors.
- MCU resets.
- Daemon restarts.
- CPU and memory usage.
- Test elapsed time.

Do not claim zero data loss unless sequence/counter evidence supports it. Define what constitutes a lost, duplicate, malformed, or intentionally dropped frame.

## 12.8 Performance measurements

Measure rather than assume:

- Average and percentile telemetry delivery latency.
- Maximum observed latency under defined load.
- Sustained frames per second.
- Payload throughput.
- CPU utilization of the userspace daemon.
- Kernel queue high-water mark.
- Firmware queue high-water mark.
- Sensor sampling jitter.
- Recovery time after a controlled MCU reset.

Describe the test setup, sample count, clock speed, SPI mode/frequency, kernel release, firmware build, and measurement method. Avoid reporting a single best-case value as representative performance.

---

# 13. Learning-by-Building Method

The project is deliberately designed so that learning and implementation happen together.

## 13.1 Weekly learning cycle

Use this cycle every week:

1. **Read (3–4 hours):** Study the relevant reference manual, subsystem documentation, tutorial, or API guide.
2. **Design (2–3 hours):** Draw a timing diagram, state machine, API contract, or module interface before coding.
3. **Implement (8–10 hours):** Build the current project component.
4. **Verify/debug (4–5 hours):** Write tests, run the hardware, inspect logs/waveforms, and debug failures.
5. **Document/review (2 hours):** Record design decisions, known issues, test evidence, and next actions.

The exact split is flexible. The non-negotiable rule is that each week's learning produces a project artifact: source code, a design document, a test, a measurement, or an architecture decision.

## 13.2 Concept mastery checklist

### Embedded C

- Explain pointer lifetime and ownership in a DMA-buffer context.
- Explain why `volatile` does not make shared data thread-safe.
- Use fixed-width integer types and understand signedness.
- Avoid buffer overrun and integer-overflow bugs.
- Separate hardware-dependent and hardware-independent modules.
- Understand compiler, linker, map file, and memory sections.
- Inspect stack and RAM use.

### ARM Cortex-M / STM32

- Read the selected MCU block diagram and memory map.
- Identify interrupt vector and NVIC concepts.
- Explain interrupt priority and ISR restrictions.
- Explain timer-triggered sampling.
- Explain I2C and SPI signal behavior.
- Explain DMA buffer ownership and completion events.
- Use a debugger to inspect registers, variables, and call stack.

### FreeRTOS

- Explain tasks and scheduling.
- Select queue, semaphore, mutex, or notification for a stated problem.
- Explain priority inversion and mitigation.
- Explain ISR-to-task signaling.
- Measure stack usage and execution behavior.
- Explain watchdog strategy.

### Linux kernel

- Explain kernel space versus user space.
- Explain the driver model and `probe()`/`remove()` lifecycle.
- Explain how Device Tree instantiates a device.
- Explain SPI controller versus SPI protocol driver.
- Explain why SPI transfers may sleep and cannot run in hard IRQ context.
- Choose mutex/spinlock/wait queue based on execution context.
- Explain character-device `read`, `write`, `poll`, and `ioctl` contracts.
- Explain resource cleanup and device removal races.

### Verification

- Derive tests from functional requirements.
- Separate unit, integration, and HIL testing.
- Use an independent Python protocol reference implementation.
- Preserve logs and test configuration.
- Use fault injection to demonstrate error detection.
- Measure performance with a documented methodology.
- Distinguish a test passing from a feature being fully verified.

---

# 14. Detailed 24-Week Schedule

Assumption: 20–25 hours per week. The schedule is a planning target, not a guarantee. Hardware identification, peripheral debugging, or kernel compatibility problems may require schedule changes.

## Phase 0 — Requirements, architecture, and platform setup (Weeks 1–2)

### Week 1 — Understand the platforms and define the system

**Learn**
- Selected STM32 MCU architecture, Cortex-M core, memory map, clock tree, and peripheral blocks.
- Nucleo board layout, ST-LINK, USB interface, headers, and board power configuration.
- Raspberry Pi 4 SPI and GPIO capabilities.
- Linux device model at a high level.
- Product requirements and interface control documents.

**Build**
- Confirm the ordered NUCLEO-F446RE and STM32F446RET6 marking; record the MB1136 board revision. Download the NUCLEO-F446RE board manual, STM32F446xC/E datasheet, reference manual, and relevant errata.
- Set up STM32CubeIDE/toolchain and flash a known-good example.
- Set up Raspberry Pi OS and record kernel version/configuration.
- Confirm Pi SPI0 and GPIO support in the selected OS; reserve SPI0 CE0/SCLK/MOSI/MISO and GPIO17 for DATA_READY.
- Create Git repository and baseline README.
- Draft system block diagram and hardware inventory.

**Evidence**
- Board identification sheet.
- Tool versions and setup instructions.
- First successful ST-LINK flash/debug session.
- Pi kernel and SPI/GPIO configuration record.

**Exit criteria**
- Can build and flash the Nucleo.
- Can connect to and administer the Pi.
- Exact MCU and board capabilities are recorded.
- NUCLEO-F446RE SPI2, DATA_READY, I2C1, debug UART, voltage, and Morpho connector mappings are recorded and checked against the physical board revision.

### Week 2 — Freeze Version 1 architecture and verification plan

**Learn**
- SPI controller/peripheral roles.
- Full-duplex SPI and pipelined command-response design.
- I2C sensor interface basics.
- Data-ready interrupt design.
- Requirements traceability and error-state modeling.

**Build**
- Freeze hardware interfaces and provisional pin allocation: Nucleo SPI2 PB12/PB13/PB14/PB15 on CN10, DATA_READY PC7, I2C1 PB8/PB9, and Raspberry Pi SPI0 plus GPIO17.
- Define SPI frame, message types, byte order, CRC, sequence semantics, and transaction pipeline.
- Define firmware and driver states.
- Write functional requirements and test matrix.
- Create architecture and protocol diagrams.
- Create initial risk register.

**Evidence**
- `docs/system_architecture.md`.
- `docs/hardware_interface.md`.
- `docs/protocol_spec.md`.
- `docs/requirements.md`.
- `docs/verification_plan.md`.

**Exit criteria**
- Interface responsibilities are clear.
- SPI response timing is unambiguous.
- Test plan covers nominal, boundary, and error behavior.

## Phase 1 — Embedded C and STM32 firmware foundation (Weeks 3–5)

### Week 3 — Firmware structure, GPIO, UART, and I2C

**Learn while building**
- C module structure, headers, pointers, enums, structs, fixed-width types.
- STM32 clock/peripheral initialization.
- GPIO configuration and UART output.
- I2C transaction behavior and sensor register access.

**Build**
- Create the firmware project using the selected Nucleo package.
- Keep generated initialization code separate from application logic where practical.
- Implement a board initialization module.
- Implement a minimal UART diagnostic logger.
- Configure one GPIO status output and one safe digital input if available.
- Probe and initialize the selected I2C sensor.
- Create a sensor interface with explicit error codes.

**Verification**
- Test sensor identity/initialization.
- Test invalid sensor address/response behavior using a controlled test path.
- Test repeated sensor reads.
- Record boot logs and sensor read errors.

**Exit criteria**
- Firmware builds and flashes reproducibly.
- UART diagnostics work.
- Sensor data can be acquired and failures are reported.

### Week 4 — Timers, ADC, interrupts, and DMA concepts

**Learn while building**
- Timer input clock and prescalers.
- Periodic sampling.
- ADC conversion and scaling.
- NVIC and interrupt priorities.
- ISR responsibilities and deferred work.
- DMA buffer ownership and completion.

**Build**
- Add periodic sensor sampling.
- Add a documented sampling interval.
- Add ADC input only if board pins and safe signal range are confirmed.
- Add a GPIO event interrupt if available and useful.
- Add DMA to one suitable path if the selected MCU supports it and the benefit is clear.
- Add counters for missed/late sampling and errors.

**Verification**
- Measure sample interval and jitter.
- Verify no duplicate processing of a completed buffer.
- Test invalid/out-of-range sample handling.
- Inspect interrupt behavior with debugger or logic analyzer when possible.

**Exit criteria**
- Data acquisition is repeatable.
- Interrupt routines are short and defer longer work.
- DMA buffer ownership is documented if DMA is used.

### Week 5 — Firmware module architecture and host-side C tests

**Learn while building**
- Driver abstraction and module boundaries.
- C unit testing.
- Circular buffers and queue behavior.
- Error-code conventions.
- Linker map and memory footprint.

**Build**
- Implement a telemetry record type.
- Implement bounded firmware queue/ring buffer.
- Implement device state machine.
- Extract protocol-independent business logic into host-testable C modules.
- Add unit tests for buffer boundaries and state transitions.
- Add build warnings and static-analysis checks that fit the toolchain.

**Verification**
- Empty/full/wraparound tests.
- Queue overflow-policy test.
- State transition tests.
- Compile with strict warnings where compatible.

**Exit criteria**
- Firmware is modular.
- Core logic has host-side automated tests.
- Memory and buffer policies are documented.

## Phase 2 — FreeRTOS and SPI protocol (Weeks 6–8)

### Week 6 — Introduce FreeRTOS scheduling

**Learn while building**
- Tasks, scheduler, task states, priorities, tick and periodic delay.
- Static versus dynamic allocation choices.
- Stack sizing and task monitoring.

**Build**
- Introduce FreeRTOS using the STM32 integration supported by the selected package.
- Separate sensor acquisition and processing responsibilities.
- Define queue boundaries and ownership.
- Add a protocol-processing task placeholder.
- Add task diagnostics and stack high-water mark reporting if supported.

**Verification**
- Validate expected acquisition rate.
- Confirm tasks do not starve one another under normal load.
- Check stack sizing under test load.

**Exit criteria**
- Multitasking firmware operates without unexplained lockups.
- Task responsibilities and priorities are documented.

### Week 7 — Queues, synchronization, watchdog, and fault states

**Learn while building**
- Queues, mutexes, semaphores, event groups, direct task notifications.
- Critical sections and ISR-safe RTOS APIs.
- Priority inversion basics.
- Watchdog policy.

**Build**
- Connect acquisition and processing through queues.
- Define safe transfer/ownership of telemetry buffers.
- Implement error-state transitions.
- Add watchdog with documented feed policy.
- Add counters for queue overflow, sensor failures, and task health.

**Verification**
- Queue-full and queue-empty behavior.
- Sensor failure while other tasks run.
- Recovery to normal operation.
- Controlled task-stall test using a test-only path.

**Exit criteria**
- No unexplained shared-data races in review.
- Faults are reported and recovery policy is explicit.

### Week 8 — SPI target mode and protocol implementation

**Learn while building**
- SPI modes, CPOL/CPHA, chip select, full-duplex transfer, target-side DMA.
- Protocol framing, endian conversion, CRC, versioning, and sequence numbers.
- Data-ready signaling and pipelined requests/responses.

**Build**
- Implement C frame encode/decode modules.
- Implement CRC-16/CCITT-FALSE.
- Implement supported message types and validation.
- Configure STM32 SPI2 peripheral/target mode on PB12/PB13/PB14/PB15; keep SPI1 PA5 unused for the host link because PA5 is connected to LD2.
- Configure transmit/receive buffers.
- Implement DATA_READY behavior.
- Add UART diagnostic command/trace output for protocol development.

**Verification**
- Shared C/Python CRC test vectors.
- Frame round-trip tests.
- Invalid magic/version/length/type/CRC tests.
- Hardware transaction tests with Pi as controller and STM32 as peripheral.
- Capture a valid exchange and annotate timing.

**Exit criteria**
- Pi and MCU exchange known frames reliably at a conservative SPI clock.
- Pipeline timing and sequence semantics are demonstrable.

## Phase 3 — Linux kernel SPI protocol driver (Weeks 9–14)

### Week 9 — Kernel development environment and first module

**Learn while building**
- Kernel versus userspace.
- Kernel configuration, module loading, module parameters, kernel logs.
- Out-of-tree module build basics.
- Kernel version compatibility.

**Build**
- Record Pi OS and kernel release.
- Install/use matching kernel headers or source/build artifacts.
- Build a minimal out-of-tree module.
- Load/unload it and inspect `dmesg`.
- Add a small module README and reproducible build target.

**Verification**
- Load/unload repeatedly.
- Confirm expected module lifecycle logs.
- Confirm clean failure on build mismatch.

**Exit criteria**
- A clean checkout can build the starter module for the documented Pi kernel.

### Week 10 — Device Tree and Linux driver model

**Learn while building**
- Device Tree nodes, compatible strings, properties, interrupts, GPIO references.
- `spi_driver`, `spi_device`, `probe()`, `remove()`, driver matching.
- Device resources and managed cleanup.

**Build**
- Create a Device Tree overlay or documented configuration for the selected SPI bus and GPIO line.
- Add a project-specific `compatible` string.
- Implement `of_match_table` and initial `probe()`/`remove()`.
- Validate that the driver binds to the device.

**Verification**
- Confirm device appears in sysfs.
- Confirm probe executes.
- Test invalid/missing Device Tree properties.
- Verify unbind/rebind behavior.

**Exit criteria**
- Driver binding and device instantiation are reproducible.

### Week 11 — SPI protocol driver transfers

**Learn while building**
- SPI message and transfer abstractions.
- Synchronous versus asynchronous transfer APIs.
- Transfer completion and error handling.
- Device-specific SPI mode/speed/word-size constraints.

**Build**
- Add a basic SPI transaction function.
- Send host poll/request frame.
- Receive and parse staged MCU response.
- Add bounded transfer timeout/error handling as appropriate for the SPI API.
- Add counters for success, invalid frame, and bus error.

**Verification**
- Compare kernel-driver transfer bytes with the userspace bring-up capture.
- Test bad CRC and unsupported versions.
- Test MCU not ready or not connected.

**Exit criteria**
- Kernel driver transfers and validates frames without using direct userspace SPI for the active device.

### Week 12 — DATA_READY interrupt and deferred work

**Learn while building**
- Linux GPIO consumer APIs.
- IRQ handler versus threaded IRQ.
- Workqueues and sleepable context.
- Interrupt trigger polarity and level/edge behavior.

**Build**
- Request DATA_READY GPIO/IRQ from Device Tree.
- Add a short hard IRQ handler and a threaded handler/work item for operations that may sleep.
- Perform SPI transfer from a suitable sleepable context.
- Implement pending-event state and interrupt deassertion behavior.

**Verification**
- Confirm no SPI operation runs in hard IRQ context.
- Test repeated events and held DATA_READY.
- Test event arrives while previous work is pending.
- Test host delay and interrupt re-entry behavior.

**Exit criteria**
- Interrupt-driven receive works and does not lose events under the documented load.

### Week 13 — Kernel queue and character-device API

**Learn while building**
- Character-device and misc-device concepts.
- `file_operations`.
- `read`, `write`, `poll`, optional `ioctl`.
- Wait queues and nonblocking I/O.
- UAPI stability and versioning.

**Build**
- Register `/dev/edgelink0`.
- Add bounded telemetry RX queue.
- Implement record-oriented `read()`.
- Implement command `write()`.
- Implement `poll()` readiness.
- Define optional minimal versioned ioctl operations.
- Document error and blocking semantics.

**Verification**
- Small/large user buffer behavior.
- Blocking and nonblocking read.
- Poll readiness.
- Invalid command and write length.
- Multiple readers/writers according to the chosen support policy.

**Exit criteria**
- A small userspace test program can read telemetry and send commands through the driver.

### Week 14 — Concurrency, error cleanup, and kernel tests

**Learn while building**
- Mutexes, spinlocks, atomics, wait queues, memory ordering at a practical level.
- Device removal and asynchronous work cancellation.
- Resource-managed cleanup.
- KUnit basics.

**Build**
- Review every shared state variable and buffer ownership rule.
- Add KUnit or portable tests for frame parser/CRC/queue logic.
- Implement robust probe failure cleanup.
- Implement remove sequence that blocks new operations and drains/cancels pending work safely.
- Add driver statistics.

**Verification**
- Repeated load/unload and bind/unbind.
- Device removal while userspace is waiting.
- MCU reset during receive.
- Queue saturation.
- Run suitable kernel tests.
- Review kernel logs for warnings and errors.

**Exit criteria**
- Driver handles documented normal/error lifecycle and is ready for userspace service integration.

## Phase 4 — Userspace, networking, and service integration (Weeks 15–17)

### Week 15 — C userspace device daemon

**Learn while building**
- File descriptors, system calls, `poll()`, signals, process lifecycle, error handling.
- CMake or Make for a small Linux application.

**Build**
- Implement `edgelinkd` in C.
- Open and read `/dev/edgelink0`.
- Send configuration requests.
- Parse status records.
- Handle `EINTR`, `EAGAIN`, and device loss.
- Add structured logs.

**Verification**
- Missing device.
- Driver unloaded while daemon runs.
- Daemon clean stop.
- Device recovery and reopen behavior.

**Exit criteria**
- Daemon can operate the device without test-only code.

### Week 16 — Network telemetry

**Learn while building**
- TCP sockets or MQTT publish/subscribe.
- Connection lifecycle and backoff.
- Serialization, timestamps, and data ownership.

**Build**
- Select TCP or MQTT for Version 1.
- Add a network publisher separated from the device-read loop.
- Add bounded queueing between local acquisition and network transmission.
- Add reconnection behavior and telemetry counters.

**Verification**
- Network unavailable at startup.
- Network disconnect during operation.
- Reconnect and resume.
- Network consumer slower than telemetry producer.

**Exit criteria**
- Network failure does not prevent local device acquisition and diagnostics.

### Week 17 — systemd and operational behavior

**Learn while building**
- systemd unit configuration.
- Service restart policies.
- Journal logging.
- Linux permissions and least privilege.

**Build**
- Package service configuration.
- Define restart behavior and dependencies.
- Add daemon configuration file.
- Add health/status command or CLI.
- Document operational troubleshooting commands.

**Verification**
- Boot start.
- Stop/start.
- Daemon crash/restart using a controlled test.
- Missing device at boot and later reappearance.

**Exit criteria**
- The host-side application behaves as a managed Linux service.

## Phase 5 — Yocto/BitBake integration (Weeks 18–19)

### Week 18 — Yocto layer and recipes

**Learn while building**
- Yocto layers, recipes, tasks, dependencies, packaging, kernel-module recipes.
- Difference between a distro image and a package-level integration.

**Build**
- Create `meta-edgelink`.
- Add a recipe for the userspace daemon.
- Add a recipe for the kernel module if the selected BSP/kernel path supports it.
- Add service unit packaging.
- Add configuration files.

**Verification**
- BitBake parses recipes.
- Packages are created.
- Dependencies are explicit.

**Exit criteria**
- Layer builds the project packages reproducibly in the selected Yocto environment.

### Week 19 — Image integration and deployment

**Learn while building**
- Image recipes and package inclusion.
- Device Tree and kernel configuration integration.
- Versioning and reproducible image artifacts.

**Build**
- Integrate packages and service into a Pi-compatible image only if a maintained BSP/layer combination is available and compatible.
- Otherwise, keep the Yocto layer/package integration as a reproducible build target and deploy to Raspberry Pi OS for physical HIL.
- Document exact layer revisions and build environment.

**Verification**
- Build cleanly from documented environment.
- Verify packages and service installation.
- Verify driver/device configuration.

**Exit criteria**
- Either a reproducible image boots on Pi, or the Yocto packaging path is documented and validated while the physical HIL platform remains on standard Pi OS. Do not claim a custom image boots unless it has been tested.

## Phase 6 — Verification, reliability, and portfolio release (Weeks 20–24)

### Week 20 — HIL framework foundation

**Learn while building**
- pytest fixtures, markers, parametrization, setup/teardown, test reporting.
- Hardware test isolation and reproducibility.

**Build**
- Platform-discovery fixture.
- Firmware/driver/OS version capture.
- Device reset and service control helpers.
- Log collection.
- Smoke tests for boot, probe, status, and telemetry.

**Verification**
- Run test suite from documented command.
- Ensure failed tests return nonzero status and preserve logs.

**Exit criteria**
- A clean smoke test is reproducible.

### Week 21 — Fault injection and protocol/system negative tests

**Learn while building**
- Fault models, negative testing, boundary testing, test oracles.

**Build**
- Add protocol corruption test tool.
- Add invalid command and sequence tests.
- Add controlled sensor failure test path.
- Add daemon stop/restart and MCU reset test.
- Capture expected driver/firmware counters.

**Verification**
- Every injected fault is detected at the expected layer.
- No malformed input causes out-of-bounds access, kernel crash, or uncontrolled reset.

**Exit criteria**
- Fault matrix has reproducible pass/fail evidence.

### Week 22 — Stress, timing, and performance

**Learn while building**
- Throughput, latency percentiles, sampling jitter, buffer occupancy, CPU/RAM monitoring.
- Difference between average and tail latency.

**Build**
- Sustained telemetry test.
- Backpressure/slow-reader test.
- High event-rate test within the board's supported limits.
- Measurement scripts and report output.

**Verification**
- Record setup and sample counts.
- Explain measurement error and limitations.
- Investigate and document bottlenecks.

**Exit criteria**
- Report contains measured, repeatable results—not guessed performance claims.

### Week 23 — Regression, static checks, and release candidate

**Learn while building**
- CI pipelines, regression selection, static analysis, reproducibility, release notes.

**Build**
- CI for host-side C tests, Python tests, protocol tests, and driver build where runner environment allows.
- Add format/lint/static-analysis checks.
- Add release metadata and version report.
- Add test summary artifact.

**Verification**
- Clean checkout build.
- Reproducible smoke suite.
- Regression logs retained.
- No unexplained failures in the release candidate.

**Exit criteria**
- Release candidate and known-issues list are prepared.

### Week 24 — Portfolio packaging and technical review

**Build**
- Final README.
- Hardware and software architecture diagrams.
- Annotated protocol exchange.
- Short demonstration recording.
- Test reports and performance report.
- Setup instructions.
- Known limitations and future work.
- Resume bullets based only on completed work.

**Technical review questions**
- Why did you choose SPI rather than UART or I2C for the host link?
- Why is the host the SPI controller and the MCU the peripheral?
- Why does the protocol pipeline responses?
- How do you prevent the MCU from overwriting an active DMA transmit buffer?
- Why is the SPI transaction not performed in a hard IRQ handler?
- Why did you choose a mutex or spinlock for each shared data path?
- How does `poll()` know telemetry is available?
- What happens when the userspace daemon stops reading?
- How does the driver handle a device reset during a transaction?
- How did you measure latency and throughput?
- Which failure did you find that was not discovered by the first version of the tests?

**Exit criteria**
- Another engineer can clone, build, run, and review the project using the documentation.
- Resume claims correspond to evidence in the repository.

---

# 15. Repository Structure

Use one repository for the integrated product, with separate top-level components.

```text
edgelink/
├── README.md
├── LICENSE
├── CONTRIBUTING.md
├── CHANGELOG.md
├── docs/
│   ├── requirements.md
│   ├── system_architecture.md
│   ├── hardware_interface.md
│   ├── board_identification.md
│   ├── firmware_architecture.md
│   ├── linux_driver_architecture.md
│   ├── protocol_spec.md
│   ├── device_tree.md
│   ├── userspace_api.md
│   ├── verification_plan.md
│   ├── requirements_traceability.csv
│   ├── fault_matrix.md
│   ├── performance_report.md
│   ├── known_issues.md
│   └── decisions/
│       ├── ADR-001-platform-roles.md
│       ├── ADR-002-spi-protocol.md
│       ├── ADR-003-buffer-policy.md
│       └── ADR-004-userspace-api.md
├── hardware/
│   ├── pinout.md
│   ├── wiring.md
│   ├── schematics/
│   └── photos/
├── firmware/
│   └── stm32/
│       ├── Core/
│       ├── App/
│       ├── Drivers/
│       ├── Platform/
│       ├── RTOS/
│       ├── Tests/
│       └── README.md
├── linux/
│   ├── driver/
│   ├── device-tree/
│   ├── uapi/
│   ├── tests/
│   └── README.md
├── userspace/
│   ├── daemon/
│   ├── cli/
│   └── README.md
├── protocol/
│   ├── include/
│   ├── src/
│   ├── python/
│   └── test_vectors/
├── tests/
│   ├── unit/
│   ├── integration/
│   ├── hil/
│   ├── fault_injection/
│   ├── soak/
│   ├── fixtures/
│   └── README.md
├── yocto/
│   └── meta-edgelink/
├── scripts/
│   ├── build_firmware.sh
│   ├── build_driver.sh
│   ├── run_unit_tests.sh
│   ├── run_hil.sh
│   └── collect_logs.sh
├── ci/
│   └── README.md
└── .github/
    └── workflows/
```

Create directories incrementally. Do not commit generated build directories, binary firmware dumps unless intentionally used as release artifacts, large logs, private keys, credentials, or unnecessary waveform captures.

---

# 16. Build, Debug, and Development Workflow

## 16.1 General engineering loop

```text
Requirement / issue
       |
       v
Read the relevant reference documentation
       |
       v
Write/update design decision or interface contract
       |
       v
Implement the smallest functional increment
       |
       v
Run unit/static checks
       |
       v
Run hardware or integration test
       |
       v
Inspect logs / debugger / logic capture
       |
       v
Fix root cause and add regression test
       |
       v
Update traceability and documentation
       |
       v
Commit a reviewable change
```

## 16.2 Git practices

Recommended branches:

- `main`: stable, documented project state.
- `develop`: integration branch if needed.
- `feature/*`: isolated feature work.
- `bugfix/*`: fixes with regression tests.

Commit practices:

- Small, focused commits.
- Commit tests with the feature they validate.
- Record design changes in an ADR or document history.
- Do not commit unreviewed generated files.
- Tag working milestones/releases.
- Use issues to track bugs and decisions.

## 16.3 Debugging practices

### STM32

- ST-LINK debugger.
- Breakpoints and watchpoints where supported.
- Call stack and register inspection.
- UART logs.
- MCU fault handler/captured fault status where feasible.
- GPIO timing markers for measuring execution intervals.

### Raspberry Pi/Linux

- `dmesg` / `journalctl`.
- `lsmod`, `modinfo`, `modprobe`.
- `/sys/bus/spi/devices/` and driver binding inspection.
- GDB for userspace daemon.
- Kernel dynamic debug and trace facilities where appropriate.
- `strace` for userspace system-call diagnosis.
- Logic analyzer for SPI and GPIO signals.

Do not start with advanced kernel tracing before the basic driver lifecycle and logs are understood.

---

# 17. CI and Regression Design

## 17.1 What CI should run

The CI pipeline should run what is feasible on a standard hosted runner:

- Protocol library C unit tests.
- Python protocol-reference tests.
- Firmware hardware-independent unit tests.
- Userspace daemon unit tests.
- Static formatting and lint checks.
- Driver build against a pinned/documented kernel header environment if reliable.
- Python test-framework unit tests.
- Documentation/link checks if practical.

Physical HIL tests should run on a self-hosted runner attached to the Raspberry Pi/STM32 bench, or be launched manually with artifacts uploaded afterward. Do not claim that a GitHub-hosted runner validates physical hardware.

## 17.2 CI stages

1. `format_and_lint`
2. `protocol_unit_tests`
3. `firmware_host_tests`
4. `userspace_tests`
5. `kernel_driver_build`
6. `python_hil_framework_tests`
7. `hardware_smoke` (self-hosted/optional)
8. `report_and_archive`

## 17.3 Regression report fields

- Git commit.
- Firmware build/version.
- Driver build/version.
- Pi kernel release.
- Nucleo board and MCU part number.
- Protocol version.
- Test suite and test ID.
- Random seed if randomized.
- Pass/fail/skip.
- Failure summary.
- Log locations.
- Start/end time.
- Test bench identification.

---

# 18. Acceptance Criteria and Definition of Done

## 18.1 Firmware release criteria

- [ ] Firmware builds from a documented clean environment.
- [ ] MCU can be flashed and debugged using the documented procedure.
- [ ] Sensor acquisition works on the selected hardware.
- [ ] Periodic sampling behavior is measured and documented.
- [ ] Error paths have defined return/status behavior.
- [ ] FreeRTOS task model is documented if FreeRTOS is enabled.
- [ ] SPI target behavior is validated on the physical board.
- [ ] Protocol CRC and parser tests pass.
- [ ] Watchdog behavior is documented and tested if enabled.
- [ ] Memory and task stack usage are reviewed.

## 18.2 Linux driver release criteria

- [ ] Driver builds for the documented kernel version/configuration.
- [ ] Device Tree binding is documented.
- [ ] Driver probes and removes cleanly.
- [ ] SPI transactions work with the STM32.
- [ ] DATA_READY handling works.
- [ ] No sleepable SPI transfer occurs in hard IRQ context.
- [ ] Frame parser validates all fields before exposing records.
- [ ] Bounded queue policy is implemented and counted.
- [ ] `read()`/`write()`/`poll()` semantics are documented and tested.
- [ ] Nonblocking behavior is tested.
- [ ] Device reset and removal races are addressed.
- [ ] Resource cleanup is reviewed.
- [ ] Kernel logs contain no unexplained warnings/errors during the release test.

## 18.3 Userspace release criteria

- [ ] Daemon communicates through `/dev/edgelink0` only.
- [ ] Device absence and recovery are handled.
- [ ] Configuration commands have readback/verification.
- [ ] Network failure does not stop local acquisition.
- [ ] systemd service lifecycle is tested.
- [ ] Logs are useful and bounded.

## 18.4 Verification release criteria

- [ ] Requirements have test mappings.
- [ ] Unit tests pass.
- [ ] Protocol tests pass.
- [ ] Kernel logic tests pass where applicable.
- [ ] HIL smoke tests pass on the physical setup.
- [ ] Negative and fault-injection tests have reproducible results.
- [ ] Soak test results are documented.
- [ ] Performance data includes a method and configuration.
- [ ] Every failure is triaged or documented as a known issue.
- [ ] No fabricated test or coverage numbers are published.

## 18.5 Portfolio release criteria

- [ ] README explains the problem and architecture.
- [ ] Hardware model and wiring are documented.
- [ ] Tool versions are recorded.
- [ ] Build and run instructions are tested by a clean checkout.
- [ ] Protocol specification is published.
- [ ] Driver/userspace API is documented.
- [ ] Test plan and traceability are published.
- [ ] Performance and stability reports are published.
- [ ] A short demonstration is available.
- [ ] Known limitations and future work are explicit.
- [ ] Resume bullets accurately reflect implementation status.

---

# 19. Resume Strategy and Evidence Mapping

## 19.1 Skills the project should add to the embedded resume

| Resume skill area | Existing evidence | New EdgeLink evidence |
|---|---|---|
| C/C++ | C++ Radio Unit CLI; basic C listed | Embedded C firmware modules, protocol library, Linux driver, C daemon |
| Embedded Linux | Custom rootfs, BitBake, CMake, GDB | Device Tree, kernel SPI driver, character device, systemd, optional Yocto layer |
| Low-level hardware | Radio Unit integration and lab hardware | STM32 peripheral configuration, I2C/SPI/GPIO/ADC, interrupts, DMA |
| RTOS | Not clearly identified in current resume | FreeRTOS task model, queues, synchronization, watchdog |
| Kernel driver development | Not clearly identified in current resume | SPI protocol driver, probe/remove, IRQ, queue, userspace API |
| Verification | Strong existing automation and test infrastructure | HIL tests for firmware-driver-system behavior and protocol fault injection |
| Debugging | GDB, backtraces, core dumps, CI logs | ST-LINK debugging, kernel logs, driver diagnostics, protocol traces |
| Build/release | CMake, BitBake, Jenkins | Reproducible firmware/driver/daemon builds and CI |

## 19.2 Resume bullets — future templates only

Use these only after the relevant feature is complete and measured.

**Project: EdgeLink — STM32-to-Linux Embedded Device Platform | C, STM32, FreeRTOS, Linux Kernel, SPI, Python**

- Designed and implemented STM32 firmware in C using [bare-metal/FreeRTOS], integrating [verified peripherals] for periodic sensor acquisition, interrupt-driven event handling, and device-health reporting.
- Developed a versioned SPI communication protocol with fixed-length frames, CRC validation, sequence tracking, and defined timeout/recovery behavior between an STM32 controller and Raspberry Pi Linux host.
- Implemented a Linux SPI protocol driver with Device Tree binding, data-ready interrupt handling, bounded kernel buffering, and a documented character-device API for telemetry and configuration.
- Built a C userspace management daemon and [TCP/MQTT] telemetry path, packaging the service with [systemd/Yocto] for reproducible deployment.
- Developed a Python/pytest HIL framework covering [actual test count] functional and fault-injection scenarios; measured [actual latency/throughput/recovery metrics] under a documented test configuration.

Replace bracketed material with actual implementation details. Do not include every bullet if the resume becomes crowded; prioritize the target job description.

## 19.3 Interview presentation

Be ready to present:

1. A two-minute system overview.
2. A five-minute hardware-to-kernel data path explanation.
3. One design trade-off (SPI pipeline, buffer policy, or interrupt model).
4. One difficult debugging story with root cause and evidence.
5. One test that caught a real bug.
6. One performance measurement and how it was obtained.
7. One limitation you consciously left out of Version 1.

A strong portfolio project includes mistakes discovered and corrected—not merely a polished demo.

---

# 20. Scope Management and Stretch Goals

Do not add stretch goals until the core end-to-end product is reliable.

## Tier 1 — Core project (required)

- STM32 sensor acquisition.
- Embedded C modules.
- Timers and interrupt handling.
- SPI target firmware.
- Versioned framed protocol with CRC and sequence handling.
- Raspberry Pi SPI protocol driver.
- DATA_READY interrupt.
- Kernel bounded queue.
- Character-device interface with read/write/poll.
- C userspace daemon.
- Python HIL regression suite.
- Fault-injection tests.
- Measured reliability/performance report.

## Tier 2 — Valuable extensions

- FreeRTOS, if not already in core.
- DMA for selected MCU acquisition/communication paths.
- Accelerometer with data-ready interrupt.
- KUnit test coverage for kernel parser/queue logic.
- Yocto package integration and a Pi-compatible image if the BSP path is manageable.
- Build-time protocol compatibility checks.
- Firmware version negotiation and controlled update workflow (without implementing a production secure boot system).
- CI self-hosted HIL runner.

## Tier 3 — Specialist extensions

Choose one based on the job family you want to target after the core project:

### Linux kernel specialization
- Submit a small, useful upstream Linux kernel documentation or driver fix after studying contribution guidelines.
- Port the driver across two carefully chosen kernel versions and document API changes.
- Add kernel tracing and demonstrate a measured bottleneck investigation.

### Networking specialization
- Add Ethernet link monitoring and a more complete telemetry client.
- Study Linux network device, packet path, and TCP/IP internals.
- Build a separate, scoped network-driver learning target if a suitable supported hardware interface becomes available.

### Platform/boot specialization
- Study U-Boot and boot flow.
- Add a documented boot-time hardware initialization dependency.
- Study firmware update and rollback architecture as a design exercise before implementation.

### PCIe/accelerator specialization
- Study PCIe enumeration, BARs, DMA, MSI/MSI-X, IOMMU, and memory ordering using simulation/documentation or a suitable platform later.
- Do not claim PCIe driver development from the SPI project.

---

# 21. Risks and Mitigations

| Risk | Impact | Mitigation |
|---|---|---|
| NUCLEO-F446RE board revision or solder-bridge state differs from assumptions | Wrong pin/peripheral assumptions | Record physical revision and inspect official board manual/schematic before wiring; verify SPI2/I2C1 routing in CubeMX |
| SPI target-mode or DMA complexity | Delays integration | Verify target mode on the selected MCU early; use fixed frames; use UART fallback only if documented and necessary |
| Protocol pipeline ambiguity | Host/MCU response mismatch | Freeze full-duplex semantics and sequence model in Phase 0; capture timing diagram |
| Pi kernel/header mismatch | Driver build failures | Pin OS/kernel release; document exact build environment; maintain a known-good baseline |
| Device Tree overlay issues | Driver never probes | Validate one configuration property at a time; inspect sysfs and kernel logs |
| Interrupt handling mistakes | Lost events or kernel instability | Keep hard IRQ short; use threaded IRQ/workqueue for sleepable SPI; test held-level behavior |
| Kernel concurrency bugs | Race, deadlock, data corruption | Document execution contexts and ownership; use appropriate locks; run stress tests and review remove path |
| Yocto BSP compatibility | Schedule growth | Defer image integration until driver works on standard Pi OS; allow package-only Yocto milestone |
| Scope creep | Core project never completes | Maintain Tier 1/2/3 scope; do not start Tier 3 before release criteria pass |
| Hardware unavailable or delayed | Blocks physical integration | Develop protocol parser and test framework with host-side mocks while waiting; do not claim HIL evidence until hardware tests run |
| Overstated resume claims | Credibility loss | Keep a feature/evidence matrix and use only completed, measured claims |

---

# 22. Learning Resources and Technical References

Use official documentation as the authority for board-specific and kernel API details. Tutorials can help explain concepts, but code and API usage must be checked against the relevant documentation/version.

## 22.1 STM32 and FreeRTOS

- ST STM32 Nucleo board documentation: https://www.st.com/en/evaluation-tools/stm32-nucleo-boards/documentation.html
- ST STM32CubeIDE documentation: https://www.st.com/en/development-tools/stm32-ides/documentation.html
- ST STM32CubeIDE product page and resources: https://www.st.com/content/st_com/en/stm32cubeide.html
- ST FreeRTOS on STM32 course: https://www.st.com/content/st_com/en/support/learning/stm32-moocs/freertos-common-microcontroller-software-interface-standard-osv2.html
- FreeRTOS documentation: https://www.freertos.org/Documentation/RTOS_book.html

Start with the manual for the exact Nucleo board, the MCU datasheet, the MCU reference manual, and errata. The generic Nucleo documentation landing page is not a substitute for the board-specific manual.

## 22.2 Linux kernel

- Linux SPI subsystem documentation: https://docs.kernel.org/driver-api/spi.html
- Linux SPI userspace API (`spidev`): https://docs.kernel.org/spi/spidev.html
- Linux GPIO consumer documentation: https://docs.kernel.org/driver-api/gpio/consumer.html
- Linux Device Tree documentation: https://docs.kernel.org/devicetree/
- Linux driver model overview: https://docs.kernel.org/driver-api/driver-model/
- Linux kfifo documentation: https://docs.kernel.org/core-api/kernel-api.html#kfifo-interface
- Linux locking documentation: https://docs.kernel.org/locking/
- Linux KUnit documentation: https://docs.kernel.org/dev-tools/kunit/index.html
- Linux kernel development process: https://docs.kernel.org/process/
- Linux kernel coding style: https://docs.kernel.org/process/coding-style.html

Check APIs against the exact kernel version used on the Pi. Kernel APIs evolve; code from an old tutorial may not match the target kernel.

## 22.3 Yocto and embedded Linux

- Yocto Project documentation: https://docs.yoctoproject.org/
- Yocto Project quick build: https://docs.yoctoproject.org/brief-yoctoprojectqs/index.html
- Raspberry Pi documentation: https://www.raspberrypi.com/documentation/

## 22.4 Testing and build tools

- pytest documentation: https://docs.pytest.org/
- Unity C test framework: https://www.throwtheswitch.org/unity
- CMock: https://www.throwtheswitch.org/cmock
- CMake documentation: https://cmake.org/documentation/
- GCC documentation: https://gcc.gnu.org/onlinedocs/
- Git documentation: https://git-scm.com/doc
- GitHub Actions: https://docs.github.com/en/actions

## 22.5 Recommended reading approach

Do not attempt to read all documentation cover-to-cover. Read only the sections needed for the current project increment, then return to the reference when an implementation question arises.

Suggested sequence:

1. STM32 board manual and MCU reference manual before pin selection.
2. STM32 peripheral HAL/LL docs while implementing each peripheral.
3. FreeRTOS task/queue/interrupt chapters when introducing the scheduler.
4. Linux SPI and driver-model docs before implementing the SPI protocol driver.
5. GPIO and IRQ docs before adding DATA_READY.
6. Character-device and `poll()` patterns before creating the userspace API.
7. Kernel locking and KUnit docs during robustness work.
8. Yocto docs only after the standard Pi OS implementation works.

---

# 23. Project Management Artifacts

## 23.1 Weekly review template

At the end of each week, update:

```text
Week:

Learning objectives completed:

Implementation completed:

Tests added or executed:

Measurements collected:

Bugs found:

Root causes / fixes:

Design decisions made:

Open questions:

Risks / blockers:

Next week's deliverable:
```

## 23.2 Design decision record template

Use one short ADR for important choices:

```text
# ADR-NNN: Title

Status: Proposed / Accepted / Superseded
Date:

## Context
What problem or constraint requires a decision?

## Decision
What approach was selected?

## Alternatives considered
What other approaches were evaluated?

## Consequences
What becomes easier, harder, safer, or more limited?

## Verification
How will the decision be tested?
```

## 23.3 Bug report template

```text
ID:
Title:
Severity:
Component:
First observed in commit/build:
Environment:
Firmware version:
Driver version:
Kernel version:
Protocol version:

Steps to reproduce:
Expected result:
Actual result:
Logs / waveform / trace:
Root cause:
Fix:
Regression test:
Status:
```

## 23.4 Requirements traceability template

| Requirement ID | Requirement summary | Firmware/module | Driver/userspace module | Test ID | Result | Evidence |
|---|---|---|---|---|---|---|
| FW-001 | MCU initialization | TBD | N/A | HIL-001 | Not run | TBD |
| PROTO-001 | Fixed frame size | Protocol library | Driver parser | HIL-006 | Not run | TBD |
| LDRV-001 | Device Tree matching | N/A | SPI driver | HIL-001 | Not run | TBD |
| USR-001 | Daemon opens device | N/A | Daemon | HIL-014 | Not run | TBD |

Update the table as requirements and tests are implemented. Never mark a test passed without execution evidence.

---

# 24. Final Definition of a Strong Portfolio Release

A successful EdgeLink release is not defined by the number of technologies listed in the README. It is defined by whether the integrated system is understandable, reproducible, testable, and supported by evidence.

The strongest final demonstration should show:

1. The STM32 booting and reporting readiness.
2. Sensor measurements being acquired and validated.
3. The STM32 preparing a telemetry frame.
4. DATA_READY being asserted.
5. The Raspberry Pi Linux driver receiving and validating the frame.
6. A userspace application reading telemetry from `/dev/edgelink0`.
7. A host command changing a supported device configuration.
8. Telemetry being forwarded through the selected network transport.
9. A Python HIL test detecting an injected protocol/communication fault.
10. The system recovering according to the documented design.
11. A report showing measured latency, throughput, errors, and test results.

The project should leave the reviewer with a clear conclusion: the developer can work across microcontroller firmware, Linux driver integration, and system verification—and can explain the trade-offs and failure modes of the system.

---

# Appendix A — Immediate Start Checklist

Complete these items before beginning implementation:

- [ ] Confirm physical NUCLEO-F446RE board revision and STM32F446RET6 MCU marking.
- [ ] Obtain board manual, MCU datasheet, reference manual, and errata.
- [ ] Confirm SPI2 target-mode support and PB12/PB13/PB14/PB15 pin exposure on Morpho CN10.
- [ ] Confirm DMA availability for the chosen SPI and ADC paths.
- [ ] Confirm board I/O voltage and electrical compatibility with Raspberry Pi GPIO.
- [ ] Record Raspberry Pi OS and kernel release.
- [ ] Confirm Pi SPI controller and GPIO interrupt support.
- [ ] Choose an initial sensor compatible with the board.
- [ ] Set up Git repository and issue tracker.
- [ ] Build and flash a known-good STM32 application.
- [ ] Establish a reproducible Pi development environment.
- [ ] Draft `docs/board_identification.md`.
- [ ] Draft and review the system architecture.
- [ ] Freeze the Version 1 SPI transaction model.

# Appendix B — Version History

| Version | Date | Change |
|---|---|---|
| 0.1 | 30 Nov 2026 | Initial comprehensive project proposal, architecture baseline, learning roadmap, requirements, verification strategy, and portfolio plan |
| 0.2 | 30 Nov 2026 | Updated hardware baseline for NUCLEO-F446RE / STM32F446RET6; selected SPI2 pin allocation and Raspberry Pi 4 wiring; added board-specific bring-up checks and official references |

---

# Appendix D — NUCLEO-F446RE Board-Specific Reference Notes

The board-specific baseline above is based on the following official documentation. Use the current revision available from the vendor when implementing the project.

1. [ST NUCLEO-F446RE product page](https://www.st.com/en/evaluation-tools/nucleo-f446re.html) — board overview, supported tools, on-board ST-LINK, connectors, and downloads.
2. [ST STM32F446RE product page](https://www.st.com/en/microcontrollers-microprocessors/stm32f446re.html) — MCU feature overview and current datasheet links.
3. [ST UM1724 — STM32 Nucleo-64 boards (MB1136) user manual](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf) — board layout, solder bridges, Arduino/Morpho connector pin mapping, and power configuration. For this project, consult the NUCLEO-F446RE rows in the connector tables and the board-specific schematic.
4. [ST DS10693 — STM32F446xC/E datasheet](https://www.st.com/resource/en/datasheet/DM00141306.pdf) — electrical limits, pin alternate functions, memory, and peripheral feature details.
5. [ST AN2606 — STM32 system-memory boot mode](https://www.st.com/resource/en/application_note/an2606-stm32-microcontroller-system-memory-boot-mode-stmicroelectronics.pdf) — includes a documented STM32F446 SPI target configuration example; use this as corroborating reference only, not as a substitute for the normal application-mode reference manual.
6. [Raspberry Pi computer hardware documentation](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html) — GPIO operation, SPI/I2C/UART interfaces, and electrical warning that Pi GPIO is 3.3 V and not 5 V tolerant.
7. [Raspberry Pi 4 Model B datasheet](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet.pdf) — 40-pin header and BCM2711 GPIO alternate-function mapping.

**Pin-mapping source cross-check:** ST UM1724 maps the NUCLEO-F446RE Morpho connector CN10 pins 16/26/28/30 to PB12/PB15/PB14/PB13 respectively. ST DS10693 lists PB12 as SPI2_NSS, PB13 as SPI2_SCK, PB14 as SPI2_MISO, and PB15 as SPI2_MOSI. Raspberry Pi's 40-pin header documentation maps physical pins 19/21/23/24 to GPIO10/SPI0_MOSI, GPIO9/SPI0_MISO, GPIO11/SPI0_SCLK, and GPIO8/SPI0_CE0_N. Reconfirm the physical pin numbering and board revision before wiring.

---

# Appendix C — Scope Reminder

The core objective is **one integrated flagship project**. Do not turn this into a collection of unrelated demos. The sensor is only a source of physical data; the engineering value is in the full path from STM32 acquisition through the SPI protocol, Linux kernel driver, userspace API, networking, and automated validation.

Build in small increments, learn each subsystem as it becomes necessary, keep the specification synchronized with the implementation, and publish only verified results.
