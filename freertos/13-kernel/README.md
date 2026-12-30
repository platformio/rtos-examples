# Inside the kernel

Lesson 13 of our FreeRTOS course. Records every decision of the scheduler.

| Step | Command |
|---|---|
| The recorder | `pio run -e recorder -t upload` |
| Look at the lists of the kernel | `pio debug -e recorder --interface=gdb -x .pioinit` |
| On a Nucleo-L476RG | `pio run -e nucleo_l476rg -t upload -t monitor` |

Stop the simulator with Ctrl+C. The folder `output/` has the output of our runs.

## Your own kernel

`own_kernel` uses a changed kernel from the folder next to this project. Make it once:

```
pio run -e recorder
cp -r .pio/libdeps/recorder/FreeRTOS-Kernel ../FreeRTOS-Kernel
patch -p1 -d ../FreeRTOS-Kernel < steps/own-kernel/run-count.patch
pio run -e own_kernel -t upload
```
