/* A radio keeps messages in memory until an answer comes. The answers come in any order. */
#include <stdio.h>

#include "board.h"
#include "pool.h"
#include "rtos.h"

#define MESSAGES 64
#define LONGEST 264

static void *messages[MESSAGES];

#ifdef WITH_POOL

typedef struct {
    uint8_t bytes[LONGEST];
} message_t;

POOL_MEMORY(memory, message_t, MESSAGES);
static pool_t pool;

static void *take(size_t length)
{
    return length <= LONGEST ? pool_take(&pool) : NULL;
}

static void give(void *message)
{
    pool_give(&pool, message);
}

static void print_memory(const char *when)
{
    char text[80];

    snprintf(text, sizeof(text), "%s: %lu blocks free", when,
             (unsigned long) (MESSAGES - pool.used));
    board_print(text);
}

#else

static void *take(size_t length)
{
    return pvPortMalloc(length);
}

static void give(void *message)
{
    vPortFree(message);
}

static void print_memory(const char *when)
{
    HeapStats_t heap;
    char text[80];

    vPortGetHeapStats(&heap);
    snprintf(text, sizeof(text), "%s: %lu bytes free, the largest piece has %lu", when,
             (unsigned long) heap.xAvailableHeapSpaceInBytes,
             (unsigned long) heap.xSizeOfLargestFreeBlockInBytes);
    board_print(text);
}

#endif

static uint32_t slowest;

static void *take_and_measure(size_t length)
{
    uint32_t start = board_counter();
    void *message = take(length);
    uint32_t time = board_counter() - start;

    if (time > slowest) {
        slowest = time;
    }
    return message;
}

static void radio_task(void *arg)
{
    uint32_t refused = 0;
    char text[60];

    (void) arg;

    print_memory("start");

    /* long and short messages in turns */
    for (int i = 0; i < MESSAGES; i++) {
        messages[i] = take_and_measure(i % 2 == 0 ? 256 : 100);
    }
    print_memory("64 messages");

    /* the long ones got their answer, the short ones still wait */
    for (int i = 0; i < MESSAGES; i += 2) {
        give(messages[i]);
    }
    print_memory("32 long ones are gone");

    /* 32 new messages, 8 bytes longer than the old ones */
    for (int i = 0; i < MESSAGES; i += 2) {
        messages[i] = take_and_measure(LONGEST);
        if (messages[i] == NULL) {
            refused++;
        }
    }
    snprintf(text, sizeof(text), "32 new messages: %lu refused", (unsigned long) refused);
    board_print(text);
#ifdef MEASURE_TIME
    snprintf(text, sizeof(text), "slowest take: %lu ns",
             (unsigned long) (slowest * 1000 / board_counter_mhz()));
    board_print(text);
#endif
    vTaskDelete(NULL);
}

void app_main(void)
{
    board_init();
    board_counter_start();
#ifdef WITH_POOL
    pool_init(&pool, memory, sizeof(memory[0]), MESSAGES);
#endif
    xTaskCreate(radio_task, "radio", STACK_BYTES(3072), NULL, 1, NULL);
}
