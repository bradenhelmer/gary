// AST Node Class Definitions
#pragma once

#include "frontend/token.h"
#include <cstddef>
#include <string_view>

struct Expr {
    int value;
};

struct PrimType {
    TokenKind type;
    bool is_array = false;
};

struct ParamDecl {
    std::string_view name;
    TokenKind type;
};

struct FunctionDecl {
    std::string_view name;
    ParamDecl *const *decls;
    std::size_t param_count;
    PrimType *return_type;
    Expr *return_expression;
};

struct GaryProgram {
    FunctionDecl *const *decls;
    std::size_t count;

public:
    void emitAST();
};
