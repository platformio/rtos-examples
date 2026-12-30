/* The output of the test framework: on the STM32 it goes to the serial port of the board */
#pragma once

#if defined(USE_HAL_DRIVER)
void board_putchar(char c);
#define UNITY_OUTPUT_START()
#define UNITY_OUTPUT_CHAR(c) board_putchar(c)
#define UNITY_OUTPUT_FLUSH()
#define UNITY_OUTPUT_COMPLETE()
#endif
