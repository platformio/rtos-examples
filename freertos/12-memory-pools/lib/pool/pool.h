/* A memory pool: blocks of one size, reserved by the compiler. Plain C, runs on every chip and
 * on your computer. */
#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct pool_block {
    struct pool_block *next;
} pool_block_t;

typedef struct {
    pool_block_t *free;
    uint32_t used;
    uint32_t most_used;
} pool_t;

/* Reserves memory for COUNT blocks, each large enough for one TYPE */
#define POOL_MEMORY(name, type, count)                                                            \
    static union {                                                                                \
        type value;                                                                               \
        pool_block_t block;                                                                       \
    } name[count]

/* pool_init(&pool, memory, sizeof(memory[0]), sizeof(memory) / sizeof(memory[0])) */
void pool_init(pool_t *pool, void *memory, size_t block_size, size_t count);

/* Returns NULL when all blocks are in use. Always takes the same number of steps. */
void *pool_take(pool_t *pool);
void pool_give(pool_t *pool, void *block);
