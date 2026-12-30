# Debugging: find slow and stuck tasks

Lesson 8 of our FreeRTOS course. A table of all tasks with their CPU time and free stack, and a deadlock.

| Step | Command |
|---|---|
| A slow filter | `pio run -e slow_filter -t upload` |
| A quick one | `pio run -e quick_filter -t upload` |
| A deadlock | `pio run -e deadlock -t upload` |
| Who holds the locks? | `pio debug -e deadlock --interface=gdb -x .pioinit` |
| Repaired | `pio run -e same_order -t upload` |
| The time for one change of the task, on a board | `pio run -e switch_nucleo_l476rg -t upload -t monitor` |
| On an ESP32 | `pio run -e esp32-s3 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
