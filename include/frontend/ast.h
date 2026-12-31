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
    UNARYOP,
    FUNC_CALL,
    ARRAY_SUBSCRIPT,
    MAP_PRIMITIVE,
    REDUCE_PRIMITIVE,
    ACC,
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
};

struct ReferenceExpr : public Expr {

    std::string_view reference;

    ReferenceExpr(std::string_view reference) : Expr(ExprKind::REFERENCE), reference(reference) {}
};

struct BinOpExpr : public Expr {
    Expr *LHS;
    Expr *RHS;
    TokenKind op;

    BinOpExpr(Expr *LHS, Expr *RHS, TokenKind op)
        : Expr(ExprKind::BINOP), LHS(LHS), RHS(RHS), op(op) {}
};

struct UnaryOpExpr : public Expr {
    Expr *expr;
    TokenKind op;
    UnaryOpExpr(Expr *expr, TokenKind op) : Expr(UNARYOP), expr(expr), op(op) {}
};

inline std::string_view describeOp(TokenKind op) {
    switch (op) {
    case TokenKind::plus:
        return "ADD";
    case TokenKind::minus:
        return "SUB";
    case TokenKind::star:
        return "MUL";
    case TokenKind::slash:
        return "DIV";
    case TokenKind::percent:
        return "MOD";
    case TokenKind::less:
        return "LESS";
    case TokenKind::lessequal:
        return "LESS_EQUAL";
    case TokenKind::greater:
        return "GREATER";
    case TokenKind::greaterequal:
        return "GREATER_EQUAL";
    default:
        return "UNKNOWN";
    }
}

struct FunctionCallExpr : public Expr {
    std::string_view id;
    Expr *const *args;
    std::size_t arg_count;

    FunctionCallExpr(std::string_view id, Expr **args, std::size_t arg_count)
        : Expr(ExprKind::FUNC_CALL), id(id), args(args), arg_count(arg_count) {}
};

struct ArraySubscriptExpr : public Expr {
    std::string_view base;
    Expr *offset;

    ArraySubscriptExpr(std::string_view base, Expr *offset)
        : Expr(ARRAY_SUBSCRIPT), base(base), offset(offset) {}
};

struct MapPrimitiveExpr : public Expr {
    std::string_view index_id;
    Expr *range_start, *range_end; // Exclusive
    Expr *map_expr;

    MapPrimitiveExpr(std::string_view index_id, Expr *range_start, Expr *range_end,
                     Expr *map_expression)
        : Expr(MAP_PRIMITIVE), index_id(index_id), range_start(range_start), range_end(range_end),
          map_expr(map_expression) {}
};

struct ReducePrimitiveExpr : public Expr {
    std::string_view index_id;
    Expr *range_start, *range_end; // Exclusive
    Expr *init_expr;
    Expr *reduce_expr;
    ReducePrimitiveExpr(std::string_view index_id, Expr *range_start, Expr *range_end,
                        Expr *init_expression, Expr *reduce_expression)
        : Expr(REDUCE_PRIMITIVE), index_id(index_id), range_start(range_start),
          range_end(range_end), init_expr(init_expression), reduce_expr(reduce_expression) {}
};

struct AccExpr : public Expr {
    AccExpr() : Expr(ACC) {}
};

void emitExpr(Expr *expr, std::size_t indent = 0);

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
