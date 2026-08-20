#include <stddef.h>
#include <unity.h>

#define T int
#define MSL_IMPLEMENT
#include <msl/vec.h>

#define countof(X) (sizeof(X) / sizeof(*(X)))

void setUp(void)
{
}

void tearDown(void)
{
}

void test_vec_operations(void)
{
    vec_int_t vec = vec_int_init();

    int nums[] = {1, 42, 7, -1, 3, -2, 10, 11, 13, 0, 0, 3, 14};

    for (size_t i = 0; i < countof(nums); ++i)
        vec_int_push(&vec, nums[i]);

    for (int i = 0; i < 10; ++i)
        TEST_ASSERT_EQUAL(vec.items[i], nums[i]);

    vec_int_deinit(&vec);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_vec_operations);
    return UNITY_END();
}
