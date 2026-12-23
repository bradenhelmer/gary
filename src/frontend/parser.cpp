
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
        // Parse param list.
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

Expr *Parser::parseExpression() { return nullptr; }
