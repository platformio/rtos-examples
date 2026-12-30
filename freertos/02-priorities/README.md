# Tasks and priorities: who runs next?

Lesson 2 of our FreeRTOS course. A task that never waits, with the same and with a higher priority. Task states, suspend, delete, regular times.

| Step | Command |
|---|---|
| A door task that never waits, same priority | `pio run -e same_priority -t upload` |
| With a higher priority: the heartbeat never comes | `pio run -e higher_priority -t upload` |
| Repaired | `pio run -e repaired -t upload` |
| Your turn: the heartbeat first | `pio run -e heartbeat_first -t upload` |
| Regular times | `pio run -e delay -t upload` and `pio run -e delay_until -t upload` |
| Task states | `pio run -e states -t upload` |
| On an ESP32 | `pio run -e esp32-c6 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
