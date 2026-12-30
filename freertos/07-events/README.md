# Notifications, timers and event groups

Lesson 7 of our FreeRTOS course. A slow timer callback delays all the others. A notification repairs it. Then a one-shot timer and an event group.

| Step | Command |
|---|---|
| A slow callback | `pio run -e slow_callback -t upload` |
| The callback only notifies | `pio run -e notification -t upload` |
| A timer that runs once | `pio run -e light -t upload` |
| Wait for two things | `pio run -e event_group -t upload` |
| On an ESP32 | `pio run -e esp32-s3 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
