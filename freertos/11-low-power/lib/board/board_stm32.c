/* Nucleo boards with STM32Cube: LED, button, and the serial port of the USB cable
 * (115200 baud). */
#if defined(USE_HAL_DRIVER)

#include "board.h"

#include <stdio.h>
#include <string.h>

#if __has_include(<FreeRTOS.h>)
#include <FreeRTOS.h>
#include <semphr.h>
#define WITH_FREERTOS 1
#endif

#if defined(STM32F767xx) /* Nucleo-F767ZI: blue LED on PB7, USART3 on PD8 */
#include "stm32f7xx_hal.h"
#define LED_PORT GPIOB
#define LED_PIN GPIO_PIN_7
#define UART USART3
#define UART_PORT GPIOD
#define UART_PIN GPIO_PIN_8
#define UART_AF GPIO_AF7_USART3
#define BUTTON_EDGE GPIO_MODE_IT_RISING
#define SOFTWARE_INTERRUPT EXTI->SWIER

static void clocks_on(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_USART3_CLK_ENABLE();
}

/* 216 MHz from the internal 16 MHz oscillator. Without this the chip runs at 16 MHz. */
static HAL_StatusTypeDef full_speed(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    osc.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState = RCC_HSI_ON;
    osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc.PLL.PLLState = RCC_PLL_ON;
    osc.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    osc.PLL.PLLM = 8;
    osc.PLL.PLLN = 216;
    osc.PLL.PLLP = RCC_PLLP_DIV2;
    osc.PLL.PLLQ = 9;
    osc.PLL.PLLR = 2;
    if (HAL_RCC_OscConfig(&osc) != HAL_OK || HAL_PWREx_EnableOverDrive() != HAL_OK) {
        return HAL_ERROR;
    }

    clk.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 |
                    RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV4;
    clk.APB2CLKDivider = RCC_HCLK_DIV2;
    return HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_7);
}

#elif defined(STM32L476xx) /* Nucleo-L476RG: green LED on PA5, USART2 on PA2 */
#include "stm32l4xx_hal.h"
#define LED_PORT GPIOA
#define LED_PIN GPIO_PIN_5
#define UART USART2
#define UART_PORT GPIOA
#define UART_PIN GPIO_PIN_2
#define UART_AF GPIO_AF7_USART2
#define BUTTON_EDGE GPIO_MODE_IT_FALLING
#define SOFTWARE_INTERRUPT EXTI->SWIER1

static void clocks_on(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
}

/* 80 MHz from the internal 16 MHz oscillator. Without this the chip runs at 4 MHz. */
static HAL_StatusTypeDef full_speed(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    osc.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState = RCC_HSI_ON;
    osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc.PLL.PLLState = RCC_PLL_ON;
    osc.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    osc.PLL.PLLM = 1;
    osc.PLL.PLLN = 10;
    osc.PLL.PLLP = RCC_PLLP_DIV7;
    osc.PLL.PLLQ = RCC_PLLQ_DIV2;
    osc.PLL.PLLR = RCC_PLLR_DIV2;
    if (HAL_RCC_OscConfig(&osc) != HAL_OK) {
        return HAL_ERROR;
    }

    clk.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 |
                    RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    clk.APB2CLKDivider = RCC_HCLK_DIV1;
    return HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_4);
}

#else
#error "Add the LED, the serial port and the clock of your board here."
#endif

static UART_HandleTypeDef uart;

#ifdef WITH_FREERTOS
static SemaphoreHandle_t print_lock;
static StaticSemaphore_t print_lock_memory;

/* Without this function, the library FreeRTOS-Kernel stops the chip when the memory for the
 * tasks is used up. Our programs look at the result of xTaskCreate() and print a message. */
void vApplicationMallocFailedHook(void)
{
}
#else
/* The clock of the HAL. The library FreeRTOS-Kernel brings its own SysTick_Handler(). */
void SysTick_Handler(void)
{
    HAL_IncTick();
}
#endif

static void stop(void)
{
    __disable_irq();
    for (;;) {
    }
}

void board_init(void)
{
    GPIO_InitTypeDef pin = {0};

    HAL_Init();
    if (full_speed() != HAL_OK) {
        stop();
    }
    clocks_on();

    pin.Pin = LED_PIN;
    pin.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(LED_PORT, &pin);

    pin.Pin = UART_PIN;
    pin.Mode = GPIO_MODE_AF_PP;
    pin.Alternate = UART_AF;
    HAL_GPIO_Init(UART_PORT, &pin);

    uart.Instance = UART;
    uart.Init.BaudRate = 115200;
    uart.Init.WordLength = UART_WORDLENGTH_8B;
    uart.Init.StopBits = UART_STOPBITS_1;
    uart.Init.Mode = UART_MODE_TX;
    if (HAL_UART_Init(&uart) != HAL_OK) {
        stop();
    }

#ifdef WITH_FREERTOS
    print_lock = xSemaphoreCreateMutexStatic(&print_lock_memory);
#endif
}

void board_led_toggle(void)
{
    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
}

uint32_t board_millis(void)
{
    return HAL_GetTick();
}

/* The processor counts its own clock cycles */
void board_counter_start(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
#if (__CORTEX_M == 7)
    DWT->LAR = 0xC5ACCE55; /* unlocks the counter, only on this core */
#endif
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t board_counter(void)
{
    return DWT->CYCCNT;
}

uint32_t board_counter_mhz(void)
{
    return SystemCoreClock / 1000000;
}

void board_print(const char *text)
{
    char line[80];
    int length;

#ifdef WITH_FREERTOS
    xSemaphoreTake(print_lock, portMAX_DELAY); /* one task at a time */
#endif
    length = snprintf(line, sizeof(line), "%6lu ms  %s\r\n", (unsigned long) board_millis(), text);
    if (length >= (int) sizeof(line)) {
        length = sizeof(line) - 1;
    }
    HAL_UART_Transmit(&uart, (uint8_t *) line, (uint16_t) length, HAL_MAX_DELAY);
#ifdef WITH_FREERTOS
    xSemaphoreGive(print_lock);
#endif
}

void board_putchar(char c)
{
    HAL_UART_Transmit(&uart, (uint8_t *) &c, 1, HAL_MAX_DELAY);
}

static IWDG_HandleTypeDef watchdog;

void board_watchdog_start(uint32_t timeout_ms)
{
    /* it counts 500 times a second, up to 4095 */
    watchdog.Instance = IWDG;
    watchdog.Init.Prescaler = IWDG_PRESCALER_64;
    watchdog.Init.Reload = timeout_ms / 2;
    watchdog.Init.Window = IWDG_WINDOW_DISABLE;
    if (HAL_IWDG_Init(&watchdog) != HAL_OK) {
        stop();
    }
}

void board_watchdog_feed(void)
{
    HAL_IWDG_Refresh(&watchdog);
}

void board_stop(const char *reason, const char *name)
{
    char line[80];
    int length;

    __disable_irq();
    length = snprintf(line, sizeof(line), "%6lu ms  %s: %s\r\n", (unsigned long) board_millis(),
                      reason, name);
    if (length >= (int) sizeof(line)) {
        length = sizeof(line) - 1;
    }
    HAL_UART_Transmit(&uart, (uint8_t *) line, (uint16_t) length, HAL_MAX_DELAY);
    stop();
}

/* Both boards have the blue button on PC13 */
static void (*button_pressed)(void);

void EXTI15_10_IRQHandler(void)
{
    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_13);
    button_pressed();
}

void board_button_init(void (*in_interrupt)(void))
{
    GPIO_InitTypeDef pin = {0};

    button_pressed = in_interrupt;
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    pin.Pin = GPIO_PIN_13;
    pin.Mode = BUTTON_EDGE;
    HAL_GPIO_Init(GPIOC, &pin);
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, BOARD_BUTTON_PRIORITY, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void board_button_press(void)
{
    SOFTWARE_INTERRUPT = GPIO_PIN_13;
}

#endif
