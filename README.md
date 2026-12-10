# STM32 FreeRTOS Sensor Monitor

Real-time sensor monitoring system on an STM32 Nucleo-C031C6 (Cortex-M0+, 12KB RAM) using FreeRTOS. Simulated in [Wokwi](https://wokwi.com/projects/482759451738155009).

## Features
- 4 FreeRTOS tasks with preemptive priority scheduling
- Inter-task communication with queues (struct messages with timestamps)
- ADC sensor reading (potentiometer as simulated sensor)
- Threshold alert with on-board LED
- Button interrupt (ISR) → binary semaphore → task (deferred interrupt processing)
- Software debounce
- Shared Serial port protected by a mutex

## Architecture
```
[ADC A1] → TaskSensor (P1) → sensorQueue → TaskPrint (P3) → alertQueue → TaskAlert (P2) → LED
[Button A0] → buttonISR → buttonSem → TaskButton (P4)
All Serial output is protected by serialMutex
```

## Tasks
| Task | Priority | Role |
|------|----------|------|
| TaskButton | 4 | Handles button press signaled by the ISR |
| TaskPrint | 3 | Processes sensor data, prints it, forwards values above threshold |
| TaskAlert | 2 | Blinks LED and prints an alert |
| TaskSensor | 1 | Reads the ADC every 1s and sends data to the queue |

## Hardware (simulated)
- Board: ST Nucleo-C031C6
- Potentiometer: SIG → A1
- Push button: A0 → GND (internal pull-up)
- LED: on-board user LED

## Project structure
- `firmware/` – final code: `sketch.ino` (setup), `tasks.cpp/.h` (tasks and ISR), `config.h` (pins, threshold, data types), `diagram.json`, `libraries.txt`
- `step*/` – incremental development steps

## How to run
Open the [Wokwi project](https://wokwi.com/projects/482759451738155009) and press ▶, or create a Nucleo-C031C6 project in Wokwi and copy the files from `firmware/`.

## Key concepts
- Preemptive priority scheduling and context switching
- Producer/consumer pattern with queues
- Deferred interrupt handling (short ISR, work done in a task)
- Mutex vs. binary semaphore (priority inheritance)
- Memory-conscious design for 12KB RAM (no printf, small task stacks)
