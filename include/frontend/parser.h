#pragma once

#include "frontend/ast.h"
#include "frontend/lexer.h"
#include "frontend/token.h"
#include "util/arena.h"
#include <string>

class Parser {

private:
    Lexer lexer;
    Token curr_tok;

    std::vector<std::string> errors;

    Arena &ast_arena;

    void advance() { curr_tok = lexer.lexToken(); }

    void addParseError(std::string message);
    void printErrors();

    // Private Parsing Methods
    FunctionDecl *parseFunctionDecl();
    PrimType *parsePrimType();
    Expr *parseExpression();

    inline void eatNewLines() {
        if (curr_tok.kind == TokenKind::newline) {
            do {
                advance();
            } while (curr_tok.kind == TokenKind::newline);
        }
    }

public:
    Parser(std::string_view source, Arena &ast_arena);

    GaryProgram *parseGaryProgram();
};
