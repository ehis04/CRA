#include "shiftnote_ringbuf.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_ringbuf_push_pop_fifo_order(void) {
    float storage[4];
    shiftnote_ringbuf_t rb;
    TEST_ASSERT_TRUE(shiftnote_ringbuf_init(&rb, storage, 4U));
    TEST_ASSERT_EQUAL_UINT(0U, shiftnote_ringbuf_count(&rb));

    shiftnote_ringbuf_push(&rb, 1.5f);
    shiftnote_ringbuf_push(&rb, 2.5f);
    TEST_ASSERT_EQUAL_UINT(2U, shiftnote_ringbuf_count(&rb));

    float val = 0.0f;
    TEST_ASSERT_TRUE(shiftnote_ringbuf_pop(&rb, &val));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 1.5f, val);
    TEST_ASSERT_TRUE(shiftnote_ringbuf_pop(&rb, &val));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 2.5f, val);
    TEST_ASSERT_FALSE(shiftnote_ringbuf_pop(&rb, &val));
}

void test_ringbuf_overwrites_oldest_when_full(void) {
    float storage[3];
    shiftnote_ringbuf_t rb;
    TEST_ASSERT_TRUE(shiftnote_ringbuf_init(&rb, storage, 3U));

    shiftnote_ringbuf_push(&rb, 10.0f);
    shiftnote_ringbuf_push(&rb, 20.0f);
    shiftnote_ringbuf_push(&rb, 30.0f);
    TEST_ASSERT_TRUE(shiftnote_ringbuf_is_full(&rb));

    shiftnote_ringbuf_push(&rb, 40.0f);
    TEST_ASSERT_EQUAL_UINT(3U, shiftnote_ringbuf_count(&rb));

    float val = 0.0f;
    TEST_ASSERT_TRUE(shiftnote_ringbuf_pop(&rb, &val));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 20.0f, val);
    TEST_ASSERT_TRUE(shiftnote_ringbuf_pop(&rb, &val));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 30.0f, val);
    TEST_ASSERT_TRUE(shiftnote_ringbuf_pop(&rb, &val));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 40.0f, val);
}

void test_ringbuf_rejects_invalid_init(void) {
    float storage[2];
    shiftnote_ringbuf_t rb;
    TEST_ASSERT_FALSE(shiftnote_ringbuf_init(NULL, storage, 2U));
    TEST_ASSERT_FALSE(shiftnote_ringbuf_init(&rb, NULL, 2U));
    TEST_ASSERT_FALSE(shiftnote_ringbuf_init(&rb, storage, 0U));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_ringbuf_push_pop_fifo_order);
    RUN_TEST(test_ringbuf_overwrites_oldest_when_full);
    RUN_TEST(test_ringbuf_rejects_invalid_init);
    return UNITY_END();
}
