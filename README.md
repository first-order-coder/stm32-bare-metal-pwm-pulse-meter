# STM32 Bare-Metal PWM Pulse Meter

## Overview

A register-level embedded firmware project focused on PWM generation and signal measurement using the STM32F030R8 microcontroller.

The project is developed in C using CMSIS device register definitions without the STM32 HAL or LL libraries, with the objective of developing a deeper understanding of hardware peripherals, timer architecture and embedded firmware development.

**Project status:** In progress

## Hardware and Development Tools

- STM32 NUCLEO-F030R8
- ARM Cortex-M0
- STM32CubeIDE
- CMSIS
- Embedded C
- Oscilloscope / logic analyzer (planned for validation)

## System Architecture

The system generates a PWM signal using TIM1. A separate timer will subsequently be configured in input capture mode to measure the generated signal's pulse width, frequency and duty cycle.

Measurement results will be transmitted to a computer through UART.

## PWM Configuration

| Parameter             | Configuration   |
| --------------------- | --------------- |
| Timer                 | TIM1            |
| Channel               | CH3             |
| GPIO                  | PA10            |
| Alternate function    | AF2             |
| Timer clock           | 8 MHz (assumed) |
| Prescaler             | 7               |
| Counter resolution    | 1 µs            |
| Auto-reload value     | 19999           |
| Capture/compare value | 1500            |
| PWM mode              | PWM Mode 1      |
| Expected frequency    | 50 Hz           |
| Expected period       | 20 ms           |
| Expected pulse width  | 1.5 ms          |
| Expected duty cycle   | 7.5%            |

## Development Roadmap

- [ ] Validate PWM generation using an oscilloscope
- [ ] Implement timer input capture
- [ ] Implement pulse-width measurement
- [ ] Implement frequency measurement
- [ ] Implement duty-cycle calculation
- [ ] Implement UART communication

## License

Original project source code is licensed under the MIT License. Third-party components retain their respective licenses.
