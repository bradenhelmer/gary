// Main test invocation.
#include <cassert>
#include <cstdio>

extern void test_lexer_main();
extern void test_arena_main();
extern void test_parser_main();

using std::printf;

int main(int argc, char *argv[]) {
    test_lexer_main();
    test_arena_main();
    test_parser_main();

    printf("All tests passed.\n");
    return 0;
}
