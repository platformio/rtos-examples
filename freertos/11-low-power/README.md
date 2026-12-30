# Low power: let the chip sleep

Lesson 11 of our FreeRTOS course. Counts how often the chip wakes up.

| Step | Command |
|---|---|
| Without sleep | `pio run -e always_awake -t upload` |
| With sleep and a task that polls | `pio run -e polling -t upload` |
| With sleep and an interrupt | `pio run -e event_driven -t upload` |
| Measure the current of a Nucleo-L476RG | `pio run -e nucleo_l476rg -t upload -t monitor` |
| On an ESP32 | `pio run -e esp32-c6 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
