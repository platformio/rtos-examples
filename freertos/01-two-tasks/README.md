# Introduction to FreeRTOS: from one big loop to two tasks

Lesson 1 of our FreeRTOS course. One project that prints a heartbeat every 500 ms and a temperature every 2 seconds, on an STM32 and on an ESP32-S3. No board needed: the first runs are in the Renode simulator.

| Step | Command |
|---|---|
| 1. Two jobs in one loop | `pio run -e step1 -t upload` |
| 2. The sensor is slow, and the heartbeat gets late | `pio run -e step2 -t upload` |
| 3. Two tasks | `pio run -e renode -t upload` |
| Your turn: a third task | `pio run -e third_task -t upload` |
| The same on a Nucleo-F767ZI | `pio run -e nucleo_f767zi -t upload -t monitor` |
| The same on an ESP32-S3-DevKitC-1 | `pio run -e esp32-s3-devkitc-1 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
