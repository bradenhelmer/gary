#pragma once

#include "frontend/token.h"
#include <format>

// Lexer class definition.
//
// As well as lexical analysis, the Lexer is also resonsible for source file management.
// This includes opening and closing the input file, and tracking line and column information.
class Lexer {

private:
    const char *start;
    const char *curr;

    int curr_line;
    int curr_col;

    void init();
    void eatWhitespace();
    Token eatCommentAndLex();
    Token lexIdOrKeyword();
    Token lexIntOrFloatLiteral();
    void throwLexError(int offset = 1) const {
        throw std::runtime_error(std::format("Unknown token starting with '{}', at {}:{}",
                                             *(curr - offset), curr_line, curr_col - offset));
    }

public:
    Lexer(std::string_view source);

    void printFile();
    Token lexToken();
    int getCurrLine() const { return curr_line; }
    int getCurrCol() const { return curr_col; }
};
