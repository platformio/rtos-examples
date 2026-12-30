# Memory: stacks, heaps and static tasks

Lesson 5 of our FreeRTOS course. Measure the stack of each task, provoke a stack overflow, compare two heaps, and use none.

| Step | Command |
|---|---|
| Measure | `pio run -e measure -t upload` |
| A stack that is too small | `pio run -e too_small -t upload` |
| Much too small: no message | `pio run -e much_too_small -t upload` |
| Two heaps | `pio run -e heap_2 -t upload` and `pio run -e heap_4 -t upload` |
| No heap | `pio run -e static -t upload` |
| On an ESP32 | `pio run -e esp32-s3 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
