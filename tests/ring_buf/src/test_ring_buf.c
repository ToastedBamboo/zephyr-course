/*
 * Ring Buffer Module - Unit Tests
 *
 * Run:
 *   west twister -T tests/ring_buf -p native_sim
 */

#include <zephyr/ztest.h>
#include <errno.h>

#include "ring_buf.h"

/*
 * Shared before hook: every suite reinitialises the ring buffer with a
 * capacity of 4 so tests start from a clean, known state. Capacity 4 is
 * enough to exercise FIFO order (push 1, 2, 3) and overflow (full at 4).
 */
static void before(void *f)
{
	ARG_UNUSED(f);
	rb_init(4);
}

/*
 * ============================================================================
 * Test Suite: ring_buf_init
 *
 * Initial state and re-initialization behaviour.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_init, NULL, NULL, before, NULL, NULL);

/* PROVIDED — study this test before writing the rest. */
ZTEST(ring_buf_init, test_fresh_state)
{
	zassert_true(rb_is_empty(), "Fresh buffer must be empty");
	zassert_equal(rb_count(), 0, "Fresh buffer count must be 0");
}

ZTEST(ring_buf_init, test_reinit_clears_state)
{
	zassert_ok(rb_push(99), "Push before reinitialization must succeed");
	zassert_ok(rb_init(4), "Reinitialization must succeed");
	zassert_true(rb_is_empty(), "Reinitialized buffer must be empty");
	zassert_equal(rb_count(), 0, "Reinitialized buffer count must be 0");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_push_pop
 *
 * Single push/pop round-trip, FIFO order, full error path.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_push_pop, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_push_pop, test_single_push_pop)
{
	int value = 0;

	zassert_ok(rb_push(42), "Push must succeed");
	zassert_ok(rb_pop(&value), "Pop must succeed");
	zassert_equal(value, 42, "Pop must return the value that was pushed");
	zassert_true(rb_is_empty(), "Buffer must be empty after the pop");
}

ZTEST(ring_buf_push_pop, test_fifo_order)
{
	for (int value = 1; value <= 3; value++) {
		zassert_ok(rb_push(value), "Push of %d must succeed", value);
	}

	for (int expected = 1; expected <= 3; expected++) {
		int value = 0;

		zassert_ok(rb_pop(&value), "Pop of %d must succeed", expected);
		zassert_equal(value, expected, "Expected FIFO value %d", expected);
	}

	zassert_true(rb_is_empty(), "Buffer must be empty after all values are popped");
}

ZTEST(ring_buf_push_pop, test_push_full_returns_enospc)
{
	for (int value = 1; value <= 4; value++) {
		zassert_ok(rb_push(value), "Push of %d must succeed", value);
	}

	zassert_true(rb_is_full(), "Buffer must be full after four pushes");
	zassert_equal(rb_push(99), -ENOSPC, "Push to a full buffer must fail with -ENOSPC");
	zassert_equal(rb_count(), 4, "Rejected push must leave the count at 4");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_boundaries
 *
 * Peek semantics and NULL-pointer boundary conditions.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_boundaries, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_boundaries, test_peek_does_not_consume)
{
	int value = 0;

	zassert_ok(rb_push(7), "Push must succeed");
	zassert_ok(rb_peek(&value), "First peek must succeed");
	zassert_equal(value, 7, "First peek must return 7");

	value = 0;
	zassert_ok(rb_peek(&value), "Second peek must succeed");
	zassert_equal(value, 7, "Second peek must return the same value");
	zassert_equal(rb_count(), 1, "Peeking must leave the count at 1");
}

ZTEST(ring_buf_boundaries, test_pop_null_returns_einval)
{
	zassert_equal(rb_pop(NULL), -EINVAL, "Pop with a NULL output pointer must fail with -EINVAL");
}

ZTEST(ring_buf_boundaries, test_is_full_after_fill)
{
	for (int value = 1; value <= 4; value++) {
		zassert_ok(rb_push(value), "Push of %d must succeed", value);
	}

	zassert_true(rb_is_full(), "Buffer must be full after four pushes");
	zassert_equal(rb_count(), 4, "Full buffer count must be 4");
}
