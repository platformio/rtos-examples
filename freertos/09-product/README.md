# A product: structure, watchdog, tests and CI

Lesson 9 of our FreeRTOS course. Needs PlatformIO Core 7.0.0 or newer. `ci.yml` is an example for GitHub Actions.

| Step | Command |
|---|---|
| Test the logic on your computer | `pio test -e native` |
| Test the device in the simulator | `pio test -e simulator` |
| A change that makes it late: the test fails | `pio test -e too_slow` |
| A stuck sensor and the watchdog | `pio run -e sensor_hangs -t upload` |
| A watchdog that is fed by a timer: useless | `pio run -e blind_watchdog -t upload` |
| On an ESP32 | `pio run -e esp32-s3 -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.
