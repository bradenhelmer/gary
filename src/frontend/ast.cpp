// AST method implementations.ast
#include "frontend/ast.h"
#include <iostream>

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
        // std::cout << "  ReturnExpression\n";
        // std::cout << "    Expression: " << decl->return_expression->value << "\n";
    }
}
