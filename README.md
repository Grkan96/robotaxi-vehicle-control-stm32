# Robotaxi Vehicle Control Unit — STM32F407 Firmware

Low-level vehicle control firmware for an autonomous electric vehicle built by our university team (SUBÜ-TETRA AISET) for the **TEKNOFEST Robotaxi Passenger Autonomous Vehicle Competition** (Original Vehicle category). The vehicle received the **Incentive Award in the Original Vehicle category at TEKNOFEST 2024**.

The STM32 board sits between the autonomy stack (ROS on the on-board computer) and the vehicle hardware: it receives speed, steering and brake commands from ROS over UART, closes the steering and speed control loops, drives the brake actuator and lights, and reports vehicle state back to ROS.

> **Team project.** This firmware was developed collaboratively by the team. I worked on in-vehicle communication (ROS ↔ STM32) and control software as part of the team.

---

## System overview

```mermaid
flowchart LR
    ROS["On-board computer<br/>(ROS)"] -- "USART2 · 4-byte command" --> MCU
    MCU -- "USART2 · 6-byte feedback" --> ROS
    RF["Wireless link (LoRa)"] -- "USART1 · remote stop" --> MCU

    subgraph MCU["STM32F407VG · 168 MHz"]
        STEER["Steering PID"]
        SPEED["Speed PID"]
        BRAKE["Brake sequencer"]
        LIGHTS["Signals & lights"]
    end

    ENC["AMT22 absolute encoder"] -- "SPI1" --> STEER
    STEER -- "TIM3 PWM (L/R)" --> SMOTOR["Steering DC motor driver"]
    HALL["Hall sensor"] -- "TIM2 input capture" --> SPEED
    SPEED -- "I2C1 · MCP4725 12-bit DAC" --> TRAC["Traction motor controller<br/>(throttle)"]
    BRAKE -- "TIM4 step PWM + DIR/EN" --> STEP["Brake stepper motor"]
    LIGHTS --> GPIO["Turn signals · brake light · headlight"]
```

## Features

| Module | What it does | Peripherals |
|---|---|---|
| ROS communication (`ros_uart.c`) | Interrupt-driven reception of 4-byte command packets with re-synchronisation after incomplete packets and automatic restart after UART errors; non-blocking 6-byte feedback | USART2 (interrupt) |
| Steering control | Reads the absolute steering angle from a CUI AMT22 encoder (checksum-verified, invalid readings rejected), maps the ROS steering request (±29 units → ±136°, clamped) and runs a PID loop driving the steering motor in both directions; centers the wheel at start-up | SPI1, TIM3 PWM, TIM14 (100 Hz loop) |
| Speed control | Measures vehicle speed from a hall sensor (period → km/h, standstill timeout, spike rejection) and runs a speed PID whose output is sent as a throttle voltage through an MCP4725 DAC; throttle is cut while braking | TIM2 input capture, TIM5, I2C1 |
| Brake | Four brake levels and a release sequence driven by a stepper motor; step counting in the TIM4 interrupt | TIM4 PWM, GPIO |
| Signals & lights | Turn signals follow the steering request, hazard pattern when reversing, brake light and headlight control | SysTick, GPIO |
| Remote stop | A wireless (LoRa) link on USART1: a reply frame whose byte 3 is `0xFE` activates the stop output (PB8) and clears steering and brake requests | USART1 |

### ROS ↔ STM32 packet format

**Command (ROS → STM32, 4 bytes)**

| Byte | Field | Notes |
|---|---|---|
| 0 | Control bits | bit0: communication active · bit1: reverse · bit2: steering sign (1 = negative) |
| 1 | Speed request | |
| 2 | Steering request | magnitude, sign comes from bit2 |
| 3 | Brake request | brake level |

**Feedback (STM32 → ROS, 6 bytes)**

| Byte | Field |
|---|---|
| 0 | Communication active flag |
| 1 | Measured speed × 10 |
| 2 | Steering feedback × 10 (normalized to the ±29 range) |
| 3 | Brake state |
| 4 | Reverse flag |
| 5 | Sync byte `0xAA` |

## Hardware & tools

- MCU: STM32F407VGT6 (Cortex-M4, 168 MHz)
- IDE / framework: STM32CubeIDE, STM32 HAL (C)
- Sensors & actuators: CUI AMT22 absolute encoder (SPI), hall-effect speed sensor, MCP4725 DAC (I2C), DC steering motor (H-bridge PWM), stepper-motor brake
- Interfaces: USART1, USART2, SPI1, I2C1, TIM2–TIM14 (CAN1 at 500 kbit/s is configured in CubeMX for future use)

## Repository layout

```
Core/Inc, Core/Src      Application code and CubeMX-generated init code
Core/Startup            Startup file
ROS_2.ioc               STM32CubeMX configuration (pins, clocks, peripherals)
*.ld                    Linker scripts
```

## Building

1. Open STM32CubeIDE and import the folder as an existing project.
2. Open `ROS_2.ioc` and run **Generate Code** once. This restores the ST HAL/CMSIS `Drivers/` folder, which is not stored in this repository.
3. Build and flash to an STM32F407VG board.

## Code quality

- Compiles without warnings with `-Wall -Wextra` for Cortex-M4.
- Control loops run in timer interrupts (100 Hz steering loop, 1 ms speed PID); UART feedback is non-blocking.
- After the competition the code was reviewed and cleaned up: unused modules and dead code were removed and several robustness issues were fixed (encoder error handling, UART re-synchronisation and error recovery, brake-timer channel, throttle cut while braking). The cleaned-up version should be bench-tested on the vehicle hardware before use.

## Third-party code

- `AMT22.c/.h` — STM32 library for CUI AMT22 encoders by Simone Di Blasi.
- STM32 HAL/CMSIS and CubeMX-generated files — © STMicroelectronics.
