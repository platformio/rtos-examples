/* The logic alone: runs on your computer and in the simulator */
#include <unity.h>

#include "alarm.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_goes_on_at_the_limit(void)
{
    TEST_ASSERT_FALSE(alarm_update(false, 299));
    TEST_ASSERT_TRUE(alarm_update(false, 300));
}

static void test_does_not_flicker(void)
{
    /* a little below the limit: stays on */
    TEST_ASSERT_TRUE(alarm_update(true, 299));
    TEST_ASSERT_TRUE(alarm_update(true, 281));
    TEST_ASSERT_FALSE(alarm_update(true, 280));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_goes_on_at_the_limit);
    RUN_TEST(test_does_not_flicker);
    return UNITY_END();
}
