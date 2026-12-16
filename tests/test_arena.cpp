#include "test_common.h"
#include "util/arena.h"
#include <cassert>
#include <concepts>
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

struct NT {

    inline static int ctor_count = 0;

    int a;
    int b;

    NT(int a, int b) : a(a), b(b) { ctor_count++; }
};

struct C {
    inline static int ctor_count = 0;
    int c;

    C(int c) : c(c) { ctor_count++; }
};

struct NT_nested {
    C c;

    NT_nested(int c) : c(C(c)) {}
};

void test_arena_nontrivial() {
    Arena arena(64);

    NT *nt_rval = arena.allocate<NT>(1, 2);
    assert(nt_rval->a == 1 && nt_rval->b == 2);

    int a = 1, b = 2;
    NT *nt_lval = arena.allocate<NT>(a, b);
    assert(nt_lval->a == 1 && nt_lval->b == 2);

    assert(NT::ctor_count == 2);

    static_assert(std::constructible_from<NT, int, int>);
    static_assert(!std::constructible_from<NT, const char *>);

    arena.reset();

    static_assert(std::constructible_from<NT_nested, int>);

    NT_nested *ntn_1 = arena.allocate<NT_nested>(1);
    assert(ntn_1->c.c == 1);
    NT_nested *ntn_2 = arena.allocate<NT_nested>(2);
    assert(ntn_2->c.c == 2);

    assert(C::ctor_count == 2);

    TEST_PASSED;
}

// Size (8)
struct Many {
    int a;
    int b;
};

void test_arena_allocate_many() {
    Arena arena(64);

    Many *m = arena.allocate_many<Many>(8);

    try {
        auto extra = arena.allocate<Many>();
        abort();
    }
    catch (const std::bad_alloc &) {
        // happy path.
    }
    TEST_PASSED;
}

void test_arena_main() {
    test_arena_init();
    test_arena_basic_allocation();
    test_arena_aligned();
    test_arena_nontrivial();
    test_arena_allocate_many();
}
