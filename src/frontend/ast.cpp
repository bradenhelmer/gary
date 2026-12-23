// AST method implementations.ast
#include "frontend/ast.h"
#include <iostream>

void GaryProgram::emitAST() {
    for (int i = 0; i < count; i++) {
        FunctionDecl *const decl = decls[i];
        std::cout << "FunctionDecl<id=" << decl->name
                  << ", return_type=" << tokenNames[decl->return_type->type] << ">\n";
        std::cout << "  ReturnExpression\n";
        std::cout << "    Expression: " << decl->return_expression->value << "\n";
    }
}
