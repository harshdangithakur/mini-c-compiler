
#include <iostream>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include <stdexcept>

#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "semantic.h"
#include "bytecode_generator.h"
#include "vm.h"

int main(int argc, char* argv[]) {
    try {
        if (argc != 2) {
            throw std::runtime_error(
                "Usage: minic <source-file.mc>"
            );
        }

        std::ifstream file(argv[1]);

        if (!file) {
            throw std::runtime_error(
                "Could not open file: " + std::string(argv[1])
            );
        }

        std::string source(
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>()
        );

        std::vector<Token> tokens = tokenize(source);

        Parser parser(tokens);
        auto statements = parser.parseProgram();

        SemanticAnalyzer analyzer;
        analyzer.analyze(statements);

        BytecodeGenerator generator;
        std::vector<Instruction> bytecode =
            generator.generate(statements);

        VirtualMachine vm;
        vm.execute(bytecode);

        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
