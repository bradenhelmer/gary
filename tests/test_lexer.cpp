// Lexer tests

#include "frontend/lexer.h"
#include "frontend/source_file.h"
#include "frontend/token.h"
#include "test_common.h"
#include <cassert>
#include <iostream>

void test_lexer_init() {
    auto input_filename = "resources/one.gary";
    Lexer lexer(SourceFile(input_filename).view());
    TEST_PASSED;
}

static void check_token(Token actual, Token expected) {
    if (actual.kind != expected.kind) {
        if ((actual.str_value.has_value() && expected.str_value.has_value()) &&
            (actual.str_value.value() != expected.str_value.value())) {

            std::cerr << "Actual: " << tokenNames[actual.kind] << " (" << actual.str_value.value()
                      << ")"
                      << " Expected: " << tokenNames[expected.kind] << " ("
                      << expected.str_value.value() << ")" << "\n";
        }
        std::cerr << "Actual: " << tokenNames[actual.kind] << ("(")
                  << " Expected: " << tokenNames[expected.kind] << "\n";
        std::terminate();
    }
    if ((actual.str_value.has_value() && expected.str_value.has_value()) &&
        (actual.str_value.value() != expected.str_value.value())) {

        std::cerr << "Actual: " << tokenNames[actual.kind] << " (" << actual.str_value.value()
                  << ")"
                  << " Expected: " << tokenNames[expected.kind] << " ("
                  << expected.str_value.value() << ")" << "\n";
    }
}

void test_lexer_dist() {
    auto dist = "resources/dist.gary";
    SourceFile source(dist);
    Lexer dist_lexer(source.view());

    constexpr Token dist_expected_tokens[] = {
        // clang-format off
        Token(TokenKind::kw_fn),
        Token(TokenKind::id, "dist"),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "ax"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_f32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "ay"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_f32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "bx"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_f32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "by"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_f32),
        Token(TokenKind::r_paren),
        Token(TokenKind::arrow),
        Token(TokenKind::kw_f32),
        Token(TokenKind::l_brace),
        Token(TokenKind::newline),
        Token(TokenKind::kw_return),
        Token(TokenKind::kw_sqrt),
        Token(TokenKind::l_paren),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "ax"),
        Token(TokenKind::minus),
        Token(TokenKind::id, "bx"),
        Token(TokenKind::r_paren),
        Token(TokenKind::star),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "ax"),
        Token(TokenKind::minus),
        Token(TokenKind::id, "bx"),
        Token(TokenKind::r_paren),
        Token(TokenKind::plus),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "ay"),
        Token(TokenKind::minus),
        Token(TokenKind::id, "by"),
        Token(TokenKind::r_paren),
        Token(TokenKind::star),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "ay"),
        Token(TokenKind::minus),
        Token(TokenKind::id, "by"),
        Token(TokenKind::r_paren),
        Token(TokenKind::r_paren),
        Token(TokenKind::semi),
        Token(TokenKind::newline),
        Token(TokenKind::r_brace),
        // clang-format on
    };

    for (auto expected_dist_token : dist_expected_tokens) {
        auto actual = dist_lexer.lexToken();
        check_token(actual, expected_dist_token);
    }
    TEST_PASSED;
}

void test_lexer_saxpy() {
    auto saxpy = "resources/saxpy.gary";
    SourceFile source(saxpy);
    Lexer saxpy_lexer(source.view());

    constexpr Token saxpy_expected_tokens[] = {
        // clang-format off
        Token(TokenKind::kw_fn),
        Token(TokenKind::id, "saxpy"),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "n"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_i32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "a"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_f32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "x"),
        Token(TokenKind::colon),
        Token(TokenKind::l_square),
        Token(TokenKind::kw_f32),
        Token(TokenKind::r_square),
        Token(TokenKind::comma),
        Token(TokenKind::id, "y"),
        Token(TokenKind::colon),
        Token(TokenKind::l_square),
        Token(TokenKind::kw_f32),
        Token(TokenKind::r_square),
        Token(TokenKind::r_paren),
        Token(TokenKind::arrow),
        Token(TokenKind::l_square),
        Token(TokenKind::kw_f32),
        Token(TokenKind::r_square),
        Token(TokenKind::l_brace),
        Token(TokenKind::newline),
        Token(TokenKind::kw_return),
        Token(TokenKind::kw_map),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "i"),
        Token(TokenKind::kw_in),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::dotdot),
        Token(TokenKind::id, "n"),
        Token(TokenKind::r_paren),
        Token(TokenKind::l_brace),
        Token(TokenKind::id, "a"),
        Token(TokenKind::star),
        Token(TokenKind::id, "x"),
        Token(TokenKind::l_square),
        Token(TokenKind::id, "i"),
        Token(TokenKind::r_square),
        Token(TokenKind::plus),
        Token(TokenKind::id, "y"),
        Token(TokenKind::l_square),
        Token(TokenKind::id, "i"),
        Token(TokenKind::r_square),
        Token(TokenKind::r_brace),
        Token(TokenKind::semi),
        Token(TokenKind::newline),
        Token(TokenKind::r_brace),
        // clang-format on
    };

    for (auto expected_saxpy_token : saxpy_expected_tokens) {
        auto actual = saxpy_lexer.lexToken();
        check_token(actual, expected_saxpy_token);
    }
    TEST_PASSED;
}

void test_lexer_dot() {
    auto dot = "resources/dot.gary";
    SourceFile source(dot);
    Lexer dot_lexer(source.view());

    constexpr Token dot_expected_tokens[] = {
        // clang-format off
        Token(TokenKind::kw_fn),
        Token(TokenKind::id, "dot"),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "n"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_i32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "x"),
        Token(TokenKind::colon),
        Token(TokenKind::l_square),
        Token(TokenKind::kw_f32),
        Token(TokenKind::r_square),
        Token(TokenKind::comma),
        Token(TokenKind::id, "y"),
        Token(TokenKind::colon),
        Token(TokenKind::l_square),
        Token(TokenKind::kw_f32),
        Token(TokenKind::r_square),
        Token(TokenKind::r_paren),
        Token(TokenKind::arrow),
        Token(TokenKind::kw_f32),
        Token(TokenKind::l_brace),
        Token(TokenKind::newline),
        Token(TokenKind::kw_return),
        Token(TokenKind::kw_reduce),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "i"),
        Token(TokenKind::kw_in),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::dotdot),
        Token(TokenKind::id, "n"),
        Token(TokenKind::comma),
        Token(TokenKind::kw_init),
        Token(TokenKind::float_literal, "0.0"),
        Token(TokenKind::r_paren),
        Token(TokenKind::l_brace),
        Token(TokenKind::kw_acc),
        Token(TokenKind::plus),
        Token(TokenKind::id, "x"),
        Token(TokenKind::l_square),
        Token(TokenKind::id, "i"),
        Token(TokenKind::r_square),
        Token(TokenKind::star),
        Token(TokenKind::id, "y"),
        Token(TokenKind::l_square),
        Token(TokenKind::id, "i"),
        Token(TokenKind::r_square),
        Token(TokenKind::r_brace),
        Token(TokenKind::semi),
        Token(TokenKind::newline),
        Token(TokenKind::r_brace),
        // clang-format on
    };

    for (auto expected_dot_token : dot_expected_tokens) {
        auto actual = dot_lexer.lexToken();
        check_token(actual, expected_dot_token);
    }
    TEST_PASSED;
}

void test_lexer_mm() {
    auto mm_test = "resources/mm_test.gary";
    SourceFile source(mm_test);
    Lexer mm_lexer(source.view());

    constexpr Token mm_expected_tokens[] = {
        // clang-format off
        Token(TokenKind::kw_fn),
        Token(TokenKind::id, "mm_test"),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "x"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_i32),
        Token(TokenKind::comma),
        Token(TokenKind::id, "y"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_i32),
        Token(TokenKind::r_paren),
        Token(TokenKind::l_brace),
        Token(TokenKind::newline),
        Token(TokenKind::kw_return),
        Token(TokenKind::l_paren),
        Token(TokenKind::kw_min),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "x"),
        Token(TokenKind::comma),
        Token(TokenKind::id, "y"),
        Token(TokenKind::r_paren),
        Token(TokenKind::minus),
        Token(TokenKind::kw_max),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "x"),
        Token(TokenKind::comma),
        Token(TokenKind::id, "y"),
        Token(TokenKind::r_paren),
        Token(TokenKind::r_paren),
        Token(TokenKind::slash),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::semi),
        Token(TokenKind::newline),
        Token(TokenKind::r_brace),
        // clang-format on
    };

    for (auto expected_mm_token : mm_expected_tokens) {
        auto actual = mm_lexer.lexToken();
        check_token(actual, expected_mm_token);
    }
    TEST_PASSED;
}

void test_lexer_modulo() {
    auto modulo_test = "resources/modulo_test.gary";
    SourceFile source(modulo_test);
    Lexer modulo_lexer(source.view());

    constexpr Token modulo_expected_tokens[] = {
        // clang-format off
        Token(TokenKind::kw_fn),
        Token(TokenKind::id, "modulo_test"),
        Token(TokenKind::l_paren),
        Token(TokenKind::id, "x"),
        Token(TokenKind::colon),
        Token(TokenKind::kw_i32),
        Token(TokenKind::r_paren),
        Token(TokenKind::l_brace),
        Token(TokenKind::newline),
        Token(TokenKind::kw_return),
        Token(TokenKind::id, "x"),
        Token(TokenKind::percent),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::semi),
        Token(TokenKind::newline),
        Token(TokenKind::r_brace),
        // clang-format on
    };

    for (auto expected_modulo_token : modulo_expected_tokens) {
        auto actual = modulo_lexer.lexToken();
        check_token(actual, expected_modulo_token);
    }
    TEST_PASSED;
}

void test_lexer_mega_comp() {
    auto mega_comp_test = "resources/mega_comp_test.gary";
    SourceFile source(mega_comp_test);
    Lexer mega_comp_lexer(source.view());

    constexpr Token mega_comp_expected_tokens[] = {
        // clang-format off
        Token(TokenKind::comment),
        Token(TokenKind::newline),
        Token(TokenKind::kw_fn),
        Token(TokenKind::id, "mega_comp_test"),
        Token(TokenKind::l_paren),
        Token(TokenKind::r_paren),
        Token(TokenKind::l_brace),
        Token(TokenKind::newline),
        Token(TokenKind::kw_return),
        Token(TokenKind::l_paren),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::equalequal),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::r_paren),
        Token(TokenKind::plus),
        Token(TokenKind::l_paren),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::exclaimequal),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::r_paren),
        Token(TokenKind::plus),
        Token(TokenKind::l_paren),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::greater),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::r_paren),
        Token(TokenKind::plus),
        Token(TokenKind::l_paren),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::greaterequal),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::r_paren),
        Token(TokenKind::plus),
        Token(TokenKind::l_paren),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::less),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::r_paren),
        Token(TokenKind::plus),
        Token(TokenKind::l_paren),
        Token(TokenKind::int_literal, "1"),
        Token(TokenKind::lessequal),
        Token(TokenKind::int_literal, "0"),
        Token(TokenKind::r_paren),
        Token(TokenKind::semi),
        Token(TokenKind::newline),
        Token(TokenKind::r_brace),
        // clang-format on
    };

    for (auto expected_mega_comp_token : mega_comp_expected_tokens) {
        auto actual = mega_comp_lexer.lexToken();
        check_token(actual, expected_mega_comp_token);
    }
    TEST_PASSED;
}

void test_lexer_main() {
    test_lexer_init();
    test_lexer_dist();
    test_lexer_saxpy();
    test_lexer_dot();
    test_lexer_mm();
    test_lexer_modulo();
    test_lexer_mega_comp();
}
