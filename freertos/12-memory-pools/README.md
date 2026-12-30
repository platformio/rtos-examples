# Memory pools

Lesson 12 of our FreeRTOS course. A heap with 9,600 free bytes refuses messages of 264 bytes. A pool does not.

| Step | Command |
|---|---|
| Test the pool on your computer | `pio test -e native` |
| The heap | `pio run -e heap -t upload` |
| The pool | `pio run -e pool -t upload` |
| On a Nucleo-L476RG, with the time | `pio run -e nucleo_l476rg_pool -t upload -t monitor` |
| On an ESP32 | `pio run -e esp32-c6 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
