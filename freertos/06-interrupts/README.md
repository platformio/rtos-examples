# Interrupts: from a button to a task

Lesson 6 of our FreeRTOS course. A button interrupt wakes a task. A wrong interrupt priority stops the kernel, and the debugger shows why.

| Step | Command |
|---|---|
| The button | `pio run -e button -t upload` |
| A wrong priority: no output | `pio run -e wrong_priority -t upload` |
| Find it | `pio debug -e wrong_priority --interface=gdb -x .pioinit` |
| On a Nucleo-F767ZI | `pio run -e nucleo_f767zi -t upload -t monitor` |
| On an ESP32 | `pio run -e esp32-c6 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
