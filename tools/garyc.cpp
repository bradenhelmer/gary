#include "frontend/parser.h"
#include "frontend/source_file.h"
#include "util/arena.h"
#include <fcntl.h>
#include <iostream>
#include <sys/mman.h>
#include <unistd.h>

int main(int argc, char *argv[]) {

    if (argc < 2) {
        std::cout << "\ngaryc Compiler for Gary - a GPU acclerated array langauge.\n\n"
                  << "Usage: garyc <file> OPTIONS\n";
        return 1;
    }

    SourceFile input_file(argv[1]);

    Arena arena(16384);

    Parser parser(input_file.view(), arena);

    GaryProgram *ast = parser.parseGaryProgram();

    auto errors = parser.getErrors();
    if (!errors.empty()) {
        parser.printErrors();
        return 1;
    }

    if (argc > 2) {
        std::string option = argv[2];
        if (option == "--emit-ast") {
            ast->emitAST();
        }
    }

    return 0;
}
