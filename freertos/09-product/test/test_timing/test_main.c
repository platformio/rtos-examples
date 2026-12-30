/* The whole device with a sensor that we control */
#include <unity.h>

#include "board.h"
#include "monitor.h"
#include "rtos.h"

static volatile int32_t temperature = 200;
static volatile bool alarm_on;
static TaskHandle_t test;

static int32_t fake_read(void)
{
    vTaskDelay(pdMS_TO_TICKS(20)); /* a sensor needs time */
    return temperature;
}

static void fake_report(int32_t value, bool alarm)
{
    (void) value;

    alarm_on = alarm;
    xTaskNotifyGive(test);
}

static void fake_alive(void)
{
}

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_alarm_comes_within_250_ms(void)
{
    uint32_t start;

    vTaskDelay(pdMS_TO_TICKS(1050)); /* between two readings */
    start = board_millis();
    temperature = 350;
    TEST_ASSERT_EQUAL_MESSAGE(1, ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(3000)), "no alarm");
    TEST_ASSERT_TRUE(alarm_on);
    TEST_ASSERT_LESS_OR_EQUAL_UINT32(250, board_millis() - start);
}

static void test_task(void *arg)
{
    (void) arg;

    UNITY_BEGIN();
    RUN_TEST(test_alarm_comes_within_250_ms);
    UNITY_END();
    vTaskSuspend(NULL);
}

void app_main(void)
{
    static const monitor_config_t config = {
        .read = fake_read,
        .report = fake_report,
        .alive = fake_alive,
    };

    board_init();
    xTaskCreate(test_task, "test", STACK_BYTES(3072), NULL, 1, &test);
    monitor_start(&config);
}
