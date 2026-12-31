
#include "frontend/parser.h"
#include "frontend/token.h"
#include <algorithm>
#include <format>
#include <iostream>

Parser::Parser(std::string_view source, Arena &ast_arena) : lexer(source), ast_arena(ast_arena) {
    errors.reserve(10);
}

void Parser::addParseError(std::string_view message) {
    errors.push_back(
        std::format("Parse error: {} at {}:{}", message, lexer.getCurrLine(), lexer.getCurrCol()));
};

void Parser::printErrors() {
    if (!errors.empty()) {
        for (const auto error : errors) {
            std::cerr << error << "\n";
        }
    }
}

GaryProgram *Parser::parseGaryProgram() {
    std::vector<FunctionDecl *> local_function_decls;

    advance();

    while (!lexer.atEnd()) {
        if (match<TokenKind::kw_fn>()) {
            if (FunctionDecl *decl = parseFunctionDecl()) {
                local_function_decls.push_back(decl);
            }
        } else {
            addParseError("Expected 'fn' or end of file.");
            syncToFn();
        }
    }

    GaryProgram *program = ast_arena.allocate<GaryProgram>();

    FunctionDecl **func_decls =
        ast_arena.allocate_many<FunctionDecl *>(local_function_decls.size());
    std::copy(local_function_decls.begin(), local_function_decls.end(), func_decls);
    program->decls = func_decls;
    program->count = local_function_decls.size();

    return program;
}

void Parser::syncToFn() {
    while (curr_tok.kind != TokenKind::kw_fn && !lexer.atEnd()) {
        advance();
    }
}

FunctionDecl *Parser::parseFunctionDecl() {

    auto func_id = expect<TokenKind::id>("function identifier.");
    if (!func_id) {
        return nullptr;
    }

    FunctionDecl *decl = ast_arena.allocate<FunctionDecl>();
    decl->name = func_id->str_value.value();

    if (!expect<TokenKind::l_paren>("'(' after function identifier")) {
        return nullptr;
    }

    if (match<TokenKind::r_paren>()) {
        decl->param_count = 0;
    } else {
        std::vector<ParamDecl *> local_param_decls;
        ParamDecl *first = parseParamDecl();
        if (!first) {
            return nullptr;
        }

        local_param_decls.push_back(first);
        while (match<TokenKind::comma>()) {
            if (ParamDecl *param_decl = parseParamDecl()) {
                local_param_decls.push_back(param_decl);
            }
        }

        if (!expect<TokenKind::r_paren>("')' after parameter declarations")) {
            return nullptr;
        }

        ParamDecl **param_decls = ast_arena.allocate_many<ParamDecl *>(local_param_decls.size());
        std::copy(local_param_decls.begin(), local_param_decls.end(), param_decls);
        decl->param_decls = param_decls;
        decl->param_count = local_param_decls.size();
    }

    if (!expect<TokenKind::arrow>("'->' after ')'")) {
        return nullptr;
    }

    PrimType *return_type = parsePrimType();

    if (!return_type) {
        return nullptr;
    }

    decl->return_type = return_type;

    if (!expect<TokenKind::l_brace>("'{' after return type")) {
        return nullptr;
    }
    if (!expect<TokenKind::kw_return>("'return' keyword at start of function body")) {
        return nullptr;
    }

    decl->return_expression = parseExpression();

    if (!expect<TokenKind::semi>("';' after return expression")) {
        return nullptr;
    }
    if (!expect<TokenKind::r_brace>("'}' after function body")) {
        return nullptr;
    }

    return decl;
}

ParamDecl *Parser::parseParamDecl() {

    auto id = expect<TokenKind::id>("parameter identifier");
    if (!id) {
        return nullptr;
    }
    ParamDecl *decl = ast_arena.allocate<ParamDecl>();
    decl->name = id->str_value.value();

    if (!expect<TokenKind::colon>("':' after parameter identifier")) {
        return nullptr;
    }

    PrimType *param_type = parsePrimType();
    if (!param_type) {
        return nullptr;
    }
    decl->type = param_type;
    return decl;
}

PrimType *Parser::parsePrimType() {
    if (match<TokenKind::l_square>()) {
        auto base_type = expect<TokenKind::kw_i32, TokenKind::kw_f32>("f32 or i32 for array type");
        if (!base_type || !expect<TokenKind::r_square>("']' after array base type")) {
            return nullptr;
        }
        return ast_arena.allocate<PrimType>(base_type->kind, true);
    }
    if (auto type = expect<TokenKind::kw_i32, TokenKind::kw_f32>("f32 or i32 for scalar type")) {
        return ast_arena.allocate<PrimType>(type->kind, false);
    }

    return nullptr;
}

Expr *Parser::parseLeaf() {
    switch (curr_tok.kind) {
    case TokenKind::id: {
        auto id_str = curr_tok.str_value.value();
        advance();
        if (match<TokenKind::l_paren>()) {

            if (match<TokenKind::r_paren>()) {
                return ast_arena.allocate<FunctionCallExpr>(id_str, nullptr, 0);
            } else {
                std::vector<Expr *> local_args;
                Expr *first = parseExpression();
                if (!first) {
                    return nullptr;
                }

                local_args.push_back(first);
                while (match<TokenKind::comma>()) {
                    if (Expr *arg = parseExpression()) {
                        local_args.push_back(arg);
                    }
                }

                if (!expect<TokenKind::r_paren>("')' after arguments")) {
                    return nullptr;
                }

                Expr **args = ast_arena.allocate_many<Expr *>(local_args.size());
                std::copy(local_args.begin(), local_args.end(), args);
                return ast_arena.allocate<FunctionCallExpr>(id_str, args, local_args.size());
            }
        }

        if (match<TokenKind::l_square>()) {
            Expr *offset = parseExpression();
            if (!offset || !expect<TokenKind::r_square>("']' after offset expression.")) {
                return nullptr;
            }
            return ast_arena.allocate<ArraySubscriptExpr>(id_str, offset);
        }

        return ast_arena.allocate<ReferenceExpr>(id_str);
    }
    case TokenKind::int_literal:
    case TokenKind::float_literal: {
        auto literal_str = curr_tok.str_value.value();
        advance();
        return ast_arena.allocate<LiteralExpr>(literal_str);
    }
    case TokenKind::l_paren: {
        advance();
        Expr *leaf = parseExpression();
        if (!expect<TokenKind::r_paren>("')' to close expression.")) {
            return nullptr;
        }
        return leaf;
    }

    case TokenKind::kw_map:
        advance();
        return parseMapPrimitive();

    case TokenKind::kw_reduce:
        advance();
        return parseReducePrimitive();

    case TokenKind::kw_acc:
        advance();
        return ast_arena.allocate<ReferenceExpr>("acc");

    default:
        addParseError("Error parsing expression!");
        return nullptr;
    }
}

Expr *Parser::parseBinOpExpression(Expr *lhs, PrecLevel min_prec) {

    TokenKind op = curr_tok.kind;
    PrecLevel next_prec = getPrecedence(op);
    if (!isBinOp(op) || next_prec <= min_prec) {
        return lhs;
    }
    advance();
    Expr *rhs = parseExpression(next_prec);
    return ast_arena.allocate<BinOpExpr>(lhs, rhs, op);
}

Expr *Parser::parseExpression(PrecLevel min_prec) {

    Expr *left = parseLeaf();
    if (!left) {
        return nullptr;
    }

    while (true) {
        Expr *node = parseBinOpExpression(left, min_prec);
        if (node == left) {
            break;
        }
        left = node;
    }

    return left;
}

MapPrimitiveExpr *Parser::parseMapPrimitive() {
    if (!expect<TokenKind::l_paren>("'(' after map keyword.")) {
        return nullptr;
    }

    auto index_id = expect<TokenKind::id>("identifer for map index.");
    if (!index_id) {
        return nullptr;
    }

    if (!expect<TokenKind::kw_in>("'in' after index identifier.")) {
        return nullptr;
    }

    Expr *range_start = parseExpression();
    if (!range_start) {
        return nullptr;
    }

    if (!expect<TokenKind::dotdot>("'..' after start range.")) {
        return nullptr;
    }

    Expr *range_end = parseExpression();
    if (!range_end) {
        return nullptr;
    }

    if (!expect<TokenKind::r_paren>("')' after end range.")) {
        return nullptr;
    }

    if (!expect<TokenKind::l_brace>("'{' after map call init.")) {
        return nullptr;
    }

    Expr *map_expression = parseExpression();
    if (!map_expression) {
        return nullptr;
    }
    if (!expect<TokenKind::r_brace>("'}' after map expression.")) {
        return nullptr;
    }

    return ast_arena.allocate<MapPrimitiveExpr>(index_id->str_value.value(), range_start, range_end,
                                                map_expression);
}

ReducePrimitiveExpr *Parser::parseReducePrimitive() {
    if (!expect<TokenKind::l_paren>("'(' after reduce keyword.")) {
        return nullptr;
    }

    auto index_id = expect<TokenKind::id>("identifer for reduce index.");
    if (!index_id) {
        return nullptr;
    }

    if (!expect<TokenKind::kw_in>("'in' after index identifier.")) {
        return nullptr;
    }

    Expr *range_start = parseExpression();
    if (!range_start) {
        return nullptr;
    }

    if (!expect<TokenKind::dotdot>("'..' after start range.")) {
        return nullptr;
    }

    Expr *range_end = parseExpression();
    if (!range_end) {
        return nullptr;
    }

    if (!expect<TokenKind::comma>("',' after end range.")) {
        return nullptr;
    }

    if (!expect<TokenKind::kw_init>("'init'.")) {
        return nullptr;
    }

    Expr *init_expr = parseExpression();
    if (!init_expr) {
        return nullptr;
    }

    if (!expect<TokenKind::r_paren>("')' after init expression.")) {
        return nullptr;
    }

    if (!expect<TokenKind::l_brace>("'{' after reducde call init.")) {
        return nullptr;
    }

    Expr *reduce_expression = parseExpression();
    if (!reduce_expression) {
        return nullptr;
    }
    if (!expect<TokenKind::r_brace>("'}' after reduce expression.")) {
        return nullptr;
    }

    return ast_arena.allocate<ReducePrimitiveExpr>(index_id->str_value.value(), range_start,
                                                   range_end, init_expr, reduce_expression);
}
