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

    // Utility
    inline void match(TokenKind kind, std::string errorMsg) {
        if (curr_tok.kind != kind) {
            addParseError(errorMsg);
        }
    }

    inline void matchAndAdvance(TokenKind kind, std::string errorMsg) {
        if (curr_tok.kind != kind) {
            addParseError(errorMsg);
        }
        advance();
    }

    // Private Parsing Methods
    FunctionDecl *parseFunctionDecl();
    PrimType *parsePrimType();
    Expr *parseExpression();

public:
    Parser(std::string_view source, Arena &ast_arena);

    GaryProgram *parseGaryProgram();
};
