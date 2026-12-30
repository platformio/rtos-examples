#include "pool.h"

/* Two tasks may use the same pool. On the computer there is only the test. */
#if defined(ESP_PLATFORM)
#include "rtos.h"
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
#define LOCK() taskENTER_CRITICAL(&lock)
#define UNLOCK() taskEXIT_CRITICAL(&lock)
#elif defined(USE_HAL_DRIVER)
#include "rtos.h"
#define LOCK() taskENTER_CRITICAL()
#define UNLOCK() taskEXIT_CRITICAL()
#else
#define LOCK()
#define UNLOCK()
#endif

void pool_init(pool_t *pool, void *memory, size_t block_size, size_t count)
{
    uint8_t *place = memory;

    pool->free = NULL;
    pool->used = 0;
    pool->most_used = 0;
    for (size_t i = count; i > 0; i--) {
        pool_block_t *block = (pool_block_t *) (place + (i - 1) * block_size);

        block->next = pool->free;
        pool->free = block;
    }
}

void *pool_take(pool_t *pool)
{
    pool_block_t *block;

    LOCK();
    block = pool->free;
    if (block != NULL) {
        pool->free = block->next;
        pool->used++;
        if (pool->used > pool->most_used) {
            pool->most_used = pool->used;
        }
    }
    UNLOCK();
    return block;
}

void pool_give(pool_t *pool, void *memory)
{
    pool_block_t *block = memory;

    LOCK();
    block->next = pool->free;
    pool->free = block;
    pool->used--;
    UNLOCK();
}
