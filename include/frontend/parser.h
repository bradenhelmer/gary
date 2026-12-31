#pragma once

#include "frontend/ast.h"
#include "frontend/lexer.h"
#include "frontend/token.h"
#include "util/arena.h"
#include <optional>
#include <string>

class Parser {

private:
    Lexer lexer;
    Token curr_tok;

    std::vector<std::string> errors;

    Arena &ast_arena;

    void advance() { curr_tok = lexer.lexToken(); }

    void addParseError(std::string_view message);

    // Utility
    template <TokenKind... Ks> inline bool match() {
        if (((curr_tok.kind == Ks) || ...)) {
            advance();
            return true;
        }
        return false;
    }

    template <TokenKind... Ks> inline std::optional<Token> expect(std::string_view what) {
        if (((curr_tok.kind == Ks) || ...)) {
            Token ret = curr_tok;
            advance();
            return ret;
        }
        addParseError(std::format("Expected {}, got {}.", what, tokenNames[curr_tok.kind]));
        return std::nullopt;
    }

    // Private Parsing Methods
    FunctionDecl *parseFunctionDecl();
    ParamDecl *parseParamDecl();
    void syncToFn();
    PrimType *parsePrimType();
    Expr *parseLeaf();
    Expr *parseBinOpExpression(Expr *lhs, PrecLevel min_prec);
    Expr *parseExpression(PrecLevel min_prec = LOWEST);
    MapPrimitiveExpr *parseMapPrimitive();
    ReducePrimitiveExpr *parseReducePrimitive();

public:
    Parser(std::string_view source, Arena &ast_arena);

    GaryProgram *parseGaryProgram();

    void printErrors();
    const std::vector<std::string> &getErrors() const { return errors; }
};
