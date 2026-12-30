# Two cores: when are two workers faster?

Lesson 10 of our FreeRTOS course. Counts prime numbers with one and two workers, with and without a shared lock.

| Step | Command |
|---|---|
| One core, in the simulator | `pio run -e simulator -t upload` |
| Two cores | `pio run -e esp32-s3 -t upload -t monitor` |
| The same board with one core | `pio run -e esp32-s3_one_core -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
