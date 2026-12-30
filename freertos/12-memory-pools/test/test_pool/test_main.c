#include <unity.h>

#include "pool.h"

typedef struct {
    uint8_t bytes[10];
} message_t;

POOL_MEMORY(memory, message_t, 3);
static pool_t pool;

void setUp(void)
{
    pool_init(&pool, memory, sizeof(memory[0]), 3);
}

void tearDown(void)
{
}

static void test_gives_every_block_once(void)
{
    void *a = pool_take(&pool);
    void *b = pool_take(&pool);
    void *c = pool_take(&pool);

    TEST_ASSERT_NOT_NULL(c);
    TEST_ASSERT_TRUE(a != b && b != c && a != c);
    TEST_ASSERT_NULL(pool_take(&pool)); /* empty: NULL, not a crash */
}

static void test_never_gets_smaller(void)
{
    /* 100000 rounds in a changing order: a heap can end up in small pieces, a pool cannot */
    for (int i = 0; i < 100000; i++) {
        void *a = pool_take(&pool);
        void *b = pool_take(&pool);

        pool_give(&pool, i % 2 ? a : b);
        pool_give(&pool, i % 2 ? b : a);
    }
    TEST_ASSERT_EQUAL_UINT32(0, pool.used);
    TEST_ASSERT_EQUAL_UINT32(2, pool.most_used);
    test_gives_every_block_once();
}

static void test_blocks_do_not_overlap(void)
{
    message_t *a = pool_take(&pool);
    message_t *b = pool_take(&pool);

    for (int i = 0; i < 10; i++) {
        a->bytes[i] = 0xAA;
        b->bytes[i] = 0xBB;
    }
    TEST_ASSERT_EACH_EQUAL_UINT8(0xAA, a->bytes, 10);
    TEST_ASSERT_EACH_EQUAL_UINT8(0xBB, b->bytes, 10);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_gives_every_block_once);
    RUN_TEST(test_never_gets_smaller);
    RUN_TEST(test_blocks_do_not_overlap);
    return UNITY_END();
}
