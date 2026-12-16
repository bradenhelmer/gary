
#include "frontend/parser.h"
#include "frontend/token.h"
#include <algorithm>
#include <format>
#include <iostream>

Parser::Parser(std::string_view source, Arena &ast_arena) : lexer(source), ast_arena(ast_arena) {
    errors.reserve(10);
}

void Parser::addParseError(std::string message) {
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

    if (curr_tok.kind == TokenKind::comment) {
        do {
            advance();
        } while (curr_tok.kind == TokenKind::comment);
    }

    if (curr_tok.kind != TokenKind::kw_fn) {
        addParseError("expected function declaration with 'fn' keyword.");
    }

    while (curr_tok.kind == TokenKind::kw_fn) {
        local_function_decls.push_back(parseFunctionDecl());
    }

    GaryProgram *program = ast_arena.allocate<GaryProgram>();

    FunctionDecl **func_decls =
        ast_arena.allocate_many<FunctionDecl *>(local_function_decls.size());
    std::copy(local_function_decls.begin(), local_function_decls.end(), func_decls);
    program->decls = func_decls;
    program->count = local_function_decls.size();

    printErrors();

    return program;
}

FunctionDecl *Parser::parseFunctionDecl() {
    // Eat the fn keyword token.
    advance();
    if (curr_tok.kind != TokenKind::id) {
        addParseError("expected function identifier.");
    }

    FunctionDecl *decl = ast_arena.allocate<FunctionDecl>();

    decl->name = curr_tok.str_value.value();

    advance();

    if (curr_tok.kind != TokenKind::l_paren) {
        addParseError("expected '(' after function identifier.");
    }

    advance();

    if (curr_tok.kind == TokenKind::r_paren) {
        decl->param_count = 0;
        advance();
    } else {
        // if (curr_tok != TokenKind::id) {
        //     addParseError()
        // }
        std::vector<ParamDecl *> local_param_decls;
        // Parse param list.
    }

    if (curr_tok.kind != TokenKind::arrow) {
        addParseError("expected '->' after ')'.");
    }

    advance();

    decl->return_type = parsePrimType();

    if (curr_tok.kind != TokenKind::l_brace) {
        addParseError("expected '{' after return type!");
    }
    advance();

    eatNewLines();

    if (curr_tok.kind != TokenKind::kw_return) {
        addParseError("expected 'return' keyword at start of function body");
    }

    advance();

    decl->return_expression = parseExpression();

    if (curr_tok.kind != TokenKind::semi) {
        addParseError("expected ';' after return expression.");
    }

    advance();

    eatNewLines();

    if (curr_tok.kind != TokenKind::r_brace) {
        std::cout << tokenNames[curr_tok.kind] << "\n";
        addParseError("expected '}' after function body.");
    }

    advance();

    return decl;
}

PrimType *Parser::parsePrimType() {
    advance();
    PrimType *pt = ast_arena.allocate<PrimType>();
    pt->type = TokenKind::kw_i32;
    return pt;
}

Expr *Parser::parseExpression() {
    advance();
    Expr *e = ast_arena.allocate<Expr>();
    e->value = 1;

    return e;
}
