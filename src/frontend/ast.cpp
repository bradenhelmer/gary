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
        std::cout << std::format("Op<{}>\n", describeOp(binOp->op));
        emitExpr(binOp->RHS, indent + 1);
        break;
    }
    case UNARYOP: {
        UnaryOpExpr *unaryOp = static_cast<UnaryOpExpr *>(expr);
        std::cout << "UnaryOpExpr:\n";
        emitIndent(indent + 1);
        std::cout << std::format("Op<{}>\n", describeOp(unaryOp->op));
        emitExpr(unaryOp->expr, indent + 1);
        break;
    }
    case FUNC_CALL: {
        FunctionCallExpr *funcCall = static_cast<FunctionCallExpr *>(expr);
        std::cout << std::format("FuncCallExpr<id={}>\n", funcCall->id);
        if (funcCall->arg_count > 0) {
            emitIndent(indent + 1);
            std::cout << "Arguments:\n";
            for (int i = 0; i < funcCall->arg_count; i++) {
                emitExpr(funcCall->args[i], indent + 2);
            }
        }
        break;
    }
    case ARRAY_SUBSCRIPT: {
        ArraySubscriptExpr *arraySubScript = static_cast<ArraySubscriptExpr *>(expr);
        std::cout << std::format("ArraySubscriptExpr<base={}>\n", arraySubScript->base);
        emitIndent(indent + 1);
        std::cout << "Offset:\n";
        emitExpr(arraySubScript->offset, indent + 2);
        break;
    }
    case MAP_PRIMITIVE: {
        MapPrimitiveExpr *mapPrimExpr = static_cast<MapPrimitiveExpr *>(expr);
        std::cout << std::format("MapPrimitiveExpr<index_id={}>\n", mapPrimExpr->index_id);
        emitIndent(indent + 1);
        std::cout << "Range Start:\n";
        emitExpr(mapPrimExpr->range_start, indent + 2);
        emitIndent(indent + 1);
        std::cout << "Range End:\n";
        emitExpr(mapPrimExpr->range_end, indent + 2);
        emitIndent(indent + 1);
        std::cout << "Map Expression:\n";
        emitExpr(mapPrimExpr->map_expr, indent + 2);
        break;
    }
    case REDUCE_PRIMITIVE: {
        ReducePrimitiveExpr *reducePrimExpr = static_cast<ReducePrimitiveExpr *>(expr);
        std::cout << std::format("reducePrimExpr<index_id={}>\n", reducePrimExpr->index_id);
        emitIndent(indent + 1);
        std::cout << "Range Start:\n";
        emitExpr(reducePrimExpr->range_start, indent + 2);
        emitIndent(indent + 1);
        std::cout << "Range End:\n";
        emitExpr(reducePrimExpr->range_end, indent + 2);
        emitIndent(indent + 1);
        std::cout << "Acc Init Expression:\n";
        emitExpr(reducePrimExpr->init_expr, indent + 2);
        emitIndent(indent + 1);
        std::cout << "Reduce Expression:\n";
        emitExpr(reducePrimExpr->reduce_expr, indent + 2);
        break;
    }
    case ACC:
        std::cout << "AccExpr\n";
        break;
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
