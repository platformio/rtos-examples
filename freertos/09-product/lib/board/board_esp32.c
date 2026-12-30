/* ESP32 with ESP-IDF. The console is ready before app_main() starts. */
#if defined(ESP_PLATFORM)

#include "board.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "sdkconfig.h"

/* The BOOT button */
#if defined(CONFIG_IDF_TARGET_ESP32) || defined(CONFIG_IDF_TARGET_ESP32S3)
#define BUTTON_PIN GPIO_NUM_0
#else /* ESP32-C3, ESP32-C6 */
#define BUTTON_PIN GPIO_NUM_9
#endif

static void (*button_pressed)(void);

void board_init(void)
{
}

void board_led_toggle(void)
{
    /* Most of these boards have an RGB LED that needs its own driver: not in this course */
}

uint32_t board_millis(void)
{
    return esp_log_timestamp();
}

void board_counter_start(void)
{
}

uint32_t board_counter(void)
{
    return (uint32_t) esp_timer_get_time();
}

uint32_t board_counter_mhz(void)
{
    return 1;
}

void board_print(const char *text)
{
    /* one printf() call is one line: ESP-IDF locks the console during the call */
    printf("%6" PRIu32 " ms  %s\n", board_millis(), text);
}

void board_putchar(char c)
{
    putchar(c);
}

void board_watchdog_start(uint32_t timeout_ms)
{
    esp_task_wdt_config_t config = {.timeout_ms = timeout_ms, .trigger_panic = true};

    ESP_ERROR_CHECK(esp_task_wdt_reconfigure(&config));
    ESP_ERROR_CHECK(esp_task_wdt_add(NULL));
}

void board_watchdog_feed(void)
{
    esp_task_wdt_reset();
}

void board_stop(const char *reason, const char *name)
{
    esp_rom_printf("%s: %s\n", reason, name);
    abort();
}

static void IRAM_ATTR button_isr(void *arg)
{
    (void) arg;
    button_pressed();
}

void board_button_init(void (*in_interrupt)(void))
{
    gpio_config_t pin = {
        .pin_bit_mask = 1ULL << BUTTON_PIN,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };

    button_pressed = in_interrupt;
    ESP_ERROR_CHECK(gpio_config(&pin));
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(BUTTON_PIN, button_isr, NULL));
}

void board_button_press(void)
{
    /* no simulator for these chips here: press the button */
}

#endif
