#include "test_common.h"
#include "util/arena.h"
#include <cassert>
#include <new>

void test_arena_init() {
    Arena a(256);
    assert(a.capacity() == 256);
    TEST_PASSED;
}

void test_arena_basic_allocation() {

    Arena a(256);
    assert(a.capacity() == 256);

    int *int1 = a.allocate<int>(1);
    int *int2 = a.allocate<int>(2);
    int *int3 = a.allocate<int>(3);

    assert(*int1 == 1);
    assert(*int2 == 2);
    assert(*int3 == 3);

    a.reset();

    // Values should remain after reset
    assert(*int1 == 1);
    assert(*int2 == 2);
    assert(*int3 == 3);

    // Allocate max
    int *last;
    for (int i = 0; i < a.capacity() / sizeof(int); i++) {
        last = a.allocate<int>(i);
        assert(*last == i);
    }
    assert(*last == (a.capacity() / sizeof(int)) - 1);

    // Test throws bad_alloc.
    try {
        int *extra = a.allocate<int>(64);
        abort();
    } catch (const std::bad_alloc &) {
        // Correct path.
    }

    TEST_PASSED;
}

struct alignas(32) A {};

struct alignas(16) B {};

void test_arena_aligned() {
    Arena aligned_test(64);

    char *c = aligned_test.allocate<char>('t');
    A *aligned_struct = aligned_test.allocate<A>();
    assert(reinterpret_cast<std::uintptr_t>(aligned_struct) % alignof(A) == 0);

    Arena aligned_bad_test(16);
    c = aligned_bad_test.allocate<char>('t');
    try {
        B *b = aligned_bad_test.allocate<B>();
        abort();
    } catch (const std::bad_alloc &) {
    }
    TEST_PASSED;
}

void test_arena_main() {
    test_arena_init();
    test_arena_basic_allocation();
    test_arena_aligned();
}
