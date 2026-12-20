#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "lexer.h"

static void printTokens(const std::string& source) {
    Lexer lexer(source);
    for (const Token& t : lexer.scanTokens()) {
        std::cout << "[" << t.line << ":" << t.column << "] "
                  << tokenTypeName(t.type) << " '" << t.lexeme << "'\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: interp [script]\n";
        return 64;
    }

    if (argc == 2) {
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "Could not open file: " << argv[1] << "\n";
            return 66;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        printTokens(buffer.str());
    } else {
        std::string line;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, line)) break;
            printTokens(line);
        }
    }
    return 0;
}