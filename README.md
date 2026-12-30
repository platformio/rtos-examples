# RTOS examples for PlatformIO

The projects of our FreeRTOS course for engineers who are new to an RTOS. Almost every project runs on chips of several vendors. The first run needs no board: it is in the [Renode](https://renode.io) simulator.

The device in most lessons is a room monitor. It reads the temperature, smooths it and reports over the serial port. This part is plain C and the same everywhere.

## FreeRTOS

| Project | Shows |
|---|---|
| [`01-two-tasks`](freertos/01-two-tasks) | From one big loop to two tasks |
| [`02-priorities`](freertos/02-priorities) | Tasks and priorities: who runs next? |
| [`03-queues`](freertos/03-queues) | Queues: pass data between tasks |
| [`04-mutexes`](freertos/04-mutexes) | Mutexes and semaphores: two tasks, one resource |
| [`05-memory`](freertos/05-memory) | Memory: stacks, heaps and static tasks |
| [`06-interrupts`](freertos/06-interrupts) | Interrupts: from a button to a task |
| [`07-events`](freertos/07-events) | Notifications, timers and event groups |
| [`08-debugging`](freertos/08-debugging) | Debugging: find slow and stuck tasks |
| [`09-product`](freertos/09-product) | A product: structure, watchdog, tests and CI |
| [`10-two-cores`](freertos/10-two-cores) | Two cores: when are two workers faster? |
| [`11-low-power`](freertos/11-low-power) | Low power: let the chip sleep |
| [`12-memory-pools`](freertos/12-memory-pools) | Memory pools |
| [`13-kernel`](freertos/13-kernel) | Inside the kernel |

## Start

Install [PlatformIO](https://docs.piolabs.com/get-started), open the folder of one project, for example `freertos/01-two-tasks`, and follow its README. Each project is complete: you can copy its folder alone.

## For maintainers

- `shared/` holds the master copy of code that several projects use. Change it there, then run `python scripts/check.py --copy`.
- `output/` in a project holds the output of real runs. `*.txt` is checked, `*.log` is not. `python scripts/check.py --run` runs the project in Renode and compares.

License: Apache 2.0
