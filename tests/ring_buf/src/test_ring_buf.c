/*
 * Ring Buffer Module - Homework Test Suite (l8-task1)
 */

#include <zephyr/ztest.h>
#include <errno.h>

#include "ring_buf.h"

static void before(void *f)
{
        ARG_UNUSED(f);
        rb_init(4);
}

/*
 * ============================================================================
 * Test Suite: ring_buf_init
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_init, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_init, test_fresh_state)
{
        zassert_true(rb_is_empty(), "Fresh buffer must be empty");
        zassert_equal(rb_count(), 0, "Fresh buffer count must be 0");
}

ZTEST(ring_buf_init, test_reinit_clears_state)
{
        zassert_equal(rb_push(99), 0, "push(99) should succeed");
        rb_init(4);
        zassert_true(rb_is_empty(), "Buffer must be empty after reinit");
        zassert_equal(rb_count(), 0, "Buffer count must be 0 after reinit");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_push_pop
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_push_pop, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_push_pop, test_single_push_pop)
{
        int v = 0;

        zassert_equal(rb_push(42), 0, "push(42) should return 0");
        zassert_equal(rb_pop(&v), 0, "pop(&v) should return 0");
        zassert_equal(v, 42, "Popped value must be 42");
        zassert_true(rb_is_empty(), "Buffer must be empty after single pop");
}

ZTEST(ring_buf_push_pop, test_fifo_order)
{
        int v = 0;

        zassert_equal(rb_push(1), 0, "push(1) should return 0");
        zassert_equal(rb_push(2), 0, "push(2) should return 0");
        zassert_equal(rb_push(3), 0, "push(3) should return 0");

        zassert_equal(rb_pop(&v), 0, "First pop should return 0");
        zassert_equal(v, 1, "First popped value must be 1");

        zassert_equal(rb_pop(&v), 0, "Second pop should return 0");
        zassert_equal(v, 2, "Second popped value must be 2");

        zassert_equal(rb_pop(&v), 0, "Third pop should return 0");
        zassert_equal(v, 3, "Third popped value must be 3");

        zassert_true(rb_is_empty(), "Buffer must be empty after popping all items");
}

ZTEST(ring_buf_push_pop, test_push_full_returns_enospc)
{
        zassert_equal(rb_push(1), 0, "push(1) should return 0");
        zassert_equal(rb_push(2), 0, "push(2) should return 0");
        zassert_equal(rb_push(3), 0, "push(3) should return 0");
        zassert_equal(rb_push(4), 0, "push(4) should return 0");

        zassert_true(rb_is_full(), "Buffer must be full after 4 pushes");
        zassert_equal(rb_push(99), -ENOSPC, "push on full buffer must return -ENOSPC");
        zassert_equal(rb_count(), 4, "Count must remain 4 after rejected push");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_boundaries
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_boundaries, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_boundaries, test_peek_does_not_consume)
{
        int v = 0;

        zassert_equal(rb_push(7), 0, "push(7) should return 0");

        zassert_equal(rb_peek(&v), 0, "First peek should return 0");
        zassert_equal(v, 7, "First peek value must be 7");

        v = 0;
        zassert_equal(rb_peek(&v), 0, "Second peek should return 0");
        zassert_equal(v, 7, "Second peek value must be 7");

        zassert_equal(rb_count(), 1, "Peek must not consume the item");
}

ZTEST(ring_buf_boundaries, test_pop_null_returns_einval)
{
        zassert_equal(rb_pop(NULL), -EINVAL, "rb_pop(NULL) must return -EINVAL");
}

ZTEST(ring_buf_boundaries, test_is_full_after_fill)
{
        zassert_equal(rb_push(1), 0, "push(1) should return 0");
        zassert_equal(rb_push(2), 0, "push(2) should return 0");
        zassert_equal(rb_push(3), 0, "push(3) should return 0");
        zassert_equal(rb_push(4), 0, "push(4) should return 0");

        zassert_true(rb_is_full(), "Buffer must be full after 4 pushes");
        zassert_equal(rb_count(), 4, "Count must be 4 after 4 pushes");
}
