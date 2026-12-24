# STM32 and RTOS learnings

## 1. Is an RTOS required? (smart greenhouse, STM32)

A super-loop runs jobs one after another, so a slow LCD update or network transfer can delay emergency detection. An RTOS such as FreeRTOS lets urgent tasks preempt less urgent ones.

| Task | Priority |
|---|---|
| Emergency detection | High (highest) |
| Temperature sensing | High |
| Humidity sensing | Medium |
| Fan control | Medium |
| Remote communication | Medium |
| LCD update | Low |

Layers: Application (tasks) -> Kernel (scheduler, queues, semaphores, mutex, timers) -> Drivers (sensor, GPIO, LCD, UART, timer) -> Hardware (STM32, sensors, fan relay, LCD, Wi-Fi/GSM).

A super-loop with interrupts could also handle a system this small. The RTOS is chosen for remote communication and future expansion.

## 2. LED blink on Nucleo-F446RE (PA5)

Code: [main.c](main.c). The LED is ON for 100 ms and OFF for 500 ms (period 600 ms, duty cycle about 16.7%). Tried in the Argynix Lab simulator: the original 500 ms toggle version.

- Enable the GPIO port clock before using a pin.
- `HAL_GPIO_TogglePin()` only flips the pin state and has no delay.
- `HAL_GPIO_WritePin()` sets a chosen state, so ON and OFF times can differ.
- `HAL_Delay()` blocks the loop; in FreeRTOS, `vTaskDelay()` lets other tasks run.
