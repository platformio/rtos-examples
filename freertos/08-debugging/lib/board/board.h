/* The only part that knows the hardware. */
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void board_init(void);
void board_led_toggle(void);

/* Milliseconds since the start. */
uint32_t board_millis(void);

/* A fast counter for statistics, and how often it counts in one microsecond. */
void board_counter_start(void);
uint32_t board_counter(void);
uint32_t board_counter_mhz(void);

/* Prints one line with the time in front. Also safe when several tasks print. */
void board_print(const char *text);

/* One character without a lock: for test frameworks. */
void board_putchar(char c);

/* For fatal errors: prints one line without FreeRTOS and stops the chip. */
void board_stop(const char *reason, const char *name);

/* The watchdog restarts the chip when nobody calls board_watchdog_feed() for this time. Start it
 * in the task that feeds it. */
void board_watchdog_start(uint32_t timeout_ms);
void board_watchdog_feed(void);

/* For a variable that keeps its value when the chip restarts without losing its power */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define BOARD_KEEP RTC_NOINIT_ATTR
#else
#define BOARD_KEEP __attribute__((section(".noinit")))
#endif

/* STM32: the priority of the button interrupt. FreeRTOS functions need 5 or a higher number. */
#ifndef BOARD_BUTTON_PRIORITY
#define BOARD_BUTTON_PRIORITY 5
#endif

/* The button of the board: the function runs in the interrupt of the button. */
void board_button_init(void (*in_interrupt)(void));

/* A press by software, for the simulator: it starts the same interrupt. */
void board_button_press(void);

#ifdef __cplusplus
}
#endif
