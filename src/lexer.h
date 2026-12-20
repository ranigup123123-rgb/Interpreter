#pragma once
#include <string>
#include <vector>
#include "token.h"

class Lexer {
public:
    explicit Lexer(const std::string& source);
    std::vector<Token> scanTokens();

private:
    std::string source;
    std::vector<Token> tokens;

    size_t start = 0;      // start of the current token
    size_t current = 0;    // character we are looking at
    size_t lineStart = 0;  // index where the current line begins
    int line = 1;
    int startLine = 1;
    int startColumn = 1;

    bool isAtEnd() const;
    char advance();
    char peek() const;
    char peekNext() const;
    bool match(char expected);

    void scanToken();
    void string();
    void number();
    void identifier();

    void addToken(TokenType type);
    void addToken(TokenType type, const std::string& text);
};