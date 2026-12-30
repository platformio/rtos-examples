/* Counts prime numbers with one task, with two tasks, and with two tasks that share a counter */
#include <stdbool.h>
#include <stdio.h>

#include "board.h"
#include "rtos.h"

#ifdef ESP_PLATFORM
#define CORES portNUM_PROCESSORS
#else
#define CORES 1
#endif

typedef struct {
    uint32_t first; /* tests first, first + step, first + 2 * step, ... */
    uint32_t step;
    bool shared;
    uint32_t found;
    TaskHandle_t boss;
} job_t;

static volatile uint32_t shared_counter;

#ifdef ESP_PLATFORM
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
#define LOCK() taskENTER_CRITICAL(&lock)
#define UNLOCK() taskEXIT_CRITICAL(&lock)
#else
#define LOCK() taskENTER_CRITICAL()
#define UNLOCK() taskEXIT_CRITICAL()
#endif

static bool is_prime(uint32_t n)
{
    for (uint32_t i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

static void worker_task(void *arg)
{
    job_t *job = arg;

    for (uint32_t n = job->first; n < PRIME_LIMIT; n += job->step) {
        if (is_prime(n)) {
            job->found++;
        }
        if (job->shared) {
            for (int i = 0; i < 10; i++) { /* a program that uses its lock all the time */
                LOCK();
                shared_counter++;
                UNLOCK();
            }
        }
    }
    xTaskNotifyGive(job->boss);
    vTaskDelete(NULL);
}

static void start_worker(job_t *job, int core)
{
    BaseType_t ok;

#ifdef ESP_PLATFORM
    ok = xTaskCreatePinnedToCore(worker_task, "worker", STACK_BYTES(3072), job, 2, NULL, core);
#else
    (void) core;
    ok = xTaskCreate(worker_task, "worker", STACK_BYTES(3072), job, 2, NULL);
#endif
    configASSERT(ok == pdPASS);
}

static void measure(const char *name, uint32_t workers, bool shared)
{
    static job_t jobs[2];
    uint32_t found = 1; /* the number 2 */
    uint32_t start = board_millis();
    char text[60];

    for (uint32_t i = 0; i < workers; i++) {
        jobs[i] = (job_t) {.first = 3 + 2 * i,
                           .step = 2 * workers,
                           .shared = shared,
                           .boss = xTaskGetCurrentTaskHandle()};
        start_worker(&jobs[i], i % CORES);
    }
    for (uint32_t i = 0; i < workers; i++) {
        ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
    }
    for (uint32_t i = 0; i < workers; i++) {
        found += jobs[i].found;
    }
    snprintf(text, sizeof(text), "%-26s %5lu ms, %lu primes", name,
             (unsigned long) (board_millis() - start), (unsigned long) found);
    board_print(text);
    vTaskDelay(pdMS_TO_TICKS(100)); /* the idle task gives back the memory of the workers */
}

static void boss_task(void *arg)
{
    (void) arg;

    for (;;) {
        measure("one worker:", 1, false);
        measure("two workers:", 2, false);
        measure("one worker, with a lock:", 1, true);
        measure("two workers, with a lock:", 2, true);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void app_main(void)
{
    char text[40];

    board_init();
    snprintf(text, sizeof(text), "FreeRTOS uses %d core(s)", CORES);
    board_print(text);
    xTaskCreate(boss_task, "boss", STACK_BYTES(3072), NULL, 3, NULL);
}
