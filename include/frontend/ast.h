// AST Node Class Definitions
#pragma once

#include "frontend/token.h"
#include <cstddef>
#include <format>
#include <string_view>

enum ExprKind {
    UNKNOWN,
    LITERAL,
    REFERENCE,
    BINOP,

};

struct Expr {
    const ExprKind kind;

    Expr() = delete;

protected:
    explicit Expr(ExprKind kind) : kind(kind) {}
};

struct LiteralExpr : public Expr {
    std::string_view literal;

    LiteralExpr(std::string_view literal) : Expr(ExprKind::LITERAL), literal(literal) {}
    std::string_view describe() { return literal; }
};

struct ReferenceExpr : public Expr {

    std::string_view reference;

    ReferenceExpr(std::string_view reference) : Expr(ExprKind::REFERENCE), reference(reference) {}
    std::string_view describe() { return reference; }
};

struct BinOpExpr : public Expr {
    Expr *LHS;
    Expr *RHS;
    TokenKind op;

    BinOpExpr(Expr *LHS, Expr *RHS, TokenKind op)
        : Expr(ExprKind::BINOP), LHS(LHS), RHS(RHS), op(op) {}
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
