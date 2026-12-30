// AST method implementations.ast
#include "frontend/ast.h"
#include <iostream>

static void emitIndent(std::size_t indent) {
    for (int i = 0; i < indent; i++) {
        std::cout << "  ";
    }
}

void emitExpr(Expr *expr, std::size_t indent) {
    emitIndent(indent);
    switch (expr->kind) {
    case REFERENCE: {
        ReferenceExpr *refExpr = static_cast<ReferenceExpr *>(expr);
        std::cout << std::format("ReferenceExpr<id={}>\n", refExpr->reference);
        break;
    }
    case LITERAL: {
        LiteralExpr *litExpr = static_cast<LiteralExpr *>(expr);
        std::cout << std::format("LiteralExpr<value={}>\n", litExpr->literal);
        break;
    }
    case BINOP: {
        BinOpExpr *binOp = static_cast<BinOpExpr *>(expr);
        std::cout << "BinOpExpr:\n";
        emitExpr(binOp->LHS, indent + 1);
        emitIndent(indent + 2);
        std::cout << std::format("Op<{}>\n", binOp->describeOp());
        emitExpr(binOp->RHS, indent + 1);
        break;
    }
    case UNKNOWN:
        std::cout << "Expr with kind UNKNOWN encountered.\n";
    }
}

void GaryProgram::emitAST() {
    for (int i = 0; i < count; i++) {
        FunctionDecl *const decl = decls[i];
        std::cout << "FunctionDecl<id=" << decl->name
                  << ", return_type=" << decl->return_type->describe() << ">\n";
        if (decl->param_count > 0) {
            std::cout << "  Params:\n";
            for (int j = 0; j < decl->param_count; j++) {
                ParamDecl *const param_decl = decl->param_decls[j];
                std::cout << "    ParamDecl<id=" << param_decl->name
                          << ", type=" << param_decl->type->describe() << ">\n";
            }
        }
        std::cout << "  Returns:\n";
        emitExpr(decl->return_expression, 2);
    }
}
