#include "frontend/parser.h"
#include "frontend/source_file.h"
#include "test_common.h"
#include "util/arena.h"
#include <cassert>

void test_parser_missing_name(Arena &ast_arena) {
    SourceFile file("resources/parser/bad_missing_name.gary");
    Parser parser(file.view(), ast_arena);
    GaryProgram *ast = parser.parseGaryProgram();
    auto errors = parser.getErrors();
    parser.printErrors();
    assert(!errors.empty() && "Got no errrors, expected 1");
    TEST_PASSED;
}

void test_parser_missing_paren(Arena &ast_arena) {
    SourceFile file("resources/parser/bad_missing_paren.gary");
    Parser parser(file.view(), ast_arena);
    GaryProgram *ast = parser.parseGaryProgram();
    auto errors = parser.getErrors();
    assert(!errors.empty() && "Got no errrors, expected 1");
    TEST_PASSED;
}

void test_parser_garbage_body(Arena &ast_arena) {
    SourceFile file("resources/parser/bad_garbage_body.gary");
    Parser parser(file.view(), ast_arena);
    GaryProgram *ast = parser.parseGaryProgram();
    auto errors = parser.getErrors();
    assert(!errors.empty() && "Got no errrors, expected 1");
    TEST_PASSED;
}

void test_parser_main() {
    Arena parse_test_arena(4096);
    test_parser_missing_name(parse_test_arena);
    test_parser_missing_paren(parse_test_arena);
    test_parser_garbage_body(parse_test_arena);
}
