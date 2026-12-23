// AST Node Class Definitions
#pragma once

#include "frontend/token.h"
#include <cstddef>
#include <format>
#include <string_view>

struct Expr {
    int value;
};

struct PrimType {
    TokenKind type;
    bool is_array = false;

    std::string describe() {
        auto base_type_str = type == TokenKind::kw_i32 ? "i32" : "f32";
        if (is_array) {
            return std::format("[{}]", base_type_str);
        }
        return base_type_str;
    }
};

struct ParamDecl {
    std::string_view name;
    PrimType *type;
};

struct FunctionDecl {
    std::string_view name;
    ParamDecl *const *param_decls;
    std::size_t param_count;
    PrimType *return_type;
    Expr *return_expression;
};

struct GaryProgram {
    FunctionDecl *const *decls;
    std::size_t count;

    void emitAST();
};
