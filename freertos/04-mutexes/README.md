# Mutexes and semaphores: two tasks, one resource

Lesson 4 of our FreeRTOS course. Two tasks count visitors and lose a third of them. Then: priority inversion.

| Step | Command |
|---|---|
| Without a lock | `pio run -e no_lock -t upload` |
| With a mutex | `pio run -e with_lock -t upload` |
| Priority inversion with a semaphore | `pio run -e inversion_semaphore -t upload` |
| The same with a mutex | `pio run -e inversion_mutex -t upload` |
| On two cores | `pio run -e esp32-s3 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
