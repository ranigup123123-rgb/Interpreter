#pragma once
#include <string>

enum class TokenType {
    // Single-character tokens
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    COMMA, SEMICOLON, MINUS, PLUS, SLASH, STAR, PERCENT,

    // One or two character tokens
    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,

    // Literals
    IDENTIFIER, STRING, NUMBER,

    // Keywords
    LET, IF, ELSE, WHILE, PRINT,
    TRUE_LIT, FALSE_LIT, NULL_LIT,
    AND, OR,

    // Special
    END_OF_FILE, ERROR
};

struct Token {
    TokenType type;
    std::string lexeme;  // the text (for STRING: contents without quotes; for ERROR: the message)
    int line;
    int column;
};

// Used only for printing/debugging. The order must match the enum above.
inline std::string tokenTypeName(TokenType type) {
    static const char* names[] = {
        "LEFT_PAREN", "RIGHT_PAREN", "LEFT_BRACE", "RIGHT_BRACE",
        "COMMA", "SEMICOLON", "MINUS", "PLUS", "SLASH", "STAR", "PERCENT",
        "BANG", "BANG_EQUAL", "EQUAL", "EQUAL_EQUAL",
        "GREATER", "GREATER_EQUAL", "LESS", "LESS_EQUAL",
        "IDENTIFIER", "STRING", "NUMBER",
        "LET", "IF", "ELSE", "WHILE", "PRINT",
        "TRUE", "FALSE", "NULL", "AND", "OR",
        "EOF", "ERROR"
    };
    return names[static_cast<int>(type)];
}