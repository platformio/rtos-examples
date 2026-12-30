# Queues: pass data between tasks

Lesson 3 of our FreeRTOS course. Eight readings and a slow radio: what gets lost with a global variable, a short queue and a long one.

| Step | Command |
|---|---|
| Global variable | `pio run -e global_variable -t upload` |
| Queue with 4 places | `pio run -e short_queue -t upload` |
| Queue with 8 places | `pio run -e long_queue -t upload` |
| Your turn: a slower radio | `pio run -e slow_radio -t upload` |
| On an ESP32 | `pio run -e esp32-s3 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
