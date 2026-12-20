#include "lexer.h"
#include <cctype>
#include <unordered_map>

static const std::unordered_map<std::string, TokenType> keywords = {
    {"let",   TokenType::LET},
    {"if",    TokenType::IF},
    {"else",  TokenType::ELSE},
    {"while", TokenType::WHILE},
    {"print", TokenType::PRINT},
    {"true",  TokenType::TRUE_LIT},
    {"false", TokenType::FALSE_LIT},
    {"null",  TokenType::NULL_LIT},
    {"and",   TokenType::AND},
    {"or",    TokenType::OR},
};

Lexer::Lexer(const std::string& source) : source(source) {}

std::vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        startLine = line;
        startColumn = static_cast<int>(start - lineStart) + 1;
        scanToken();
    }
    tokens.push_back({TokenType::END_OF_FILE, "", line,
                      static_cast<int>(current - lineStart) + 1});
    return tokens;
}

bool Lexer::isAtEnd() const { return current >= source.size(); }

char Lexer::advance() { return source[current++]; }

char Lexer::peek() const { return isAtEnd() ? '\0' : source[current]; }

char Lexer::peekNext() const {
    return (current + 1 >= source.size()) ? '\0' : source[current + 1];
}

bool Lexer::match(char expected) {
    if (isAtEnd() || source[current] != expected) return false;
    current++;
    return true;
}

void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '{': addToken(TokenType::LEFT_BRACE); break;
        case '}': addToken(TokenType::RIGHT_BRACE); break;
        case ',': addToken(TokenType::COMMA); break;
        case ';': addToken(TokenType::SEMICOLON); break;
        case '-': addToken(TokenType::MINUS); break;
        case '+': addToken(TokenType::PLUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '%': addToken(TokenType::PERCENT); break;

        case '!': addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG); break;
        case '=': addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
        case '<': addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
        case '>': addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;

        case '/':
            if (match('/')) {
                // A comment goes until the end of the line
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TokenType::SLASH);
            }
            break;

        case ' ':
        case '\r':
        case '\t':
            break;

        case '\n':
            line++;
            lineStart = current;
            break;

        case '"': string(); break;

        default:
            if (std::isdigit(static_cast<unsigned char>(c))) {
                number();
            } else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                identifier();
            } else {
                addToken(TokenType::ERROR, std::string("Unexpected character '") + c + "'.");
            }
            break;
    }
}

void Lexer::string() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') {
            line++;
            lineStart = current + 1;
        }
        advance();
    }
    if (isAtEnd()) {
        addToken(TokenType::ERROR, "Unterminated string.");
        return;
    }
    advance();  // closing quote
    // Contents without the surrounding quotes
    addToken(TokenType::STRING, source.substr(start + 1, current - start - 2));
}

void Lexer::number() {
    while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekNext()))) {
        advance();  // the '.'
        while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    }
    addToken(TokenType::NUMBER);
}

void Lexer::identifier() {
    while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') advance();
    std::string text = source.substr(start, current - start);
    auto it = keywords.find(text);
    addToken(it != keywords.end() ? it->second : TokenType::IDENTIFIER);
}

void Lexer::addToken(TokenType type) {
    addToken(type, source.substr(start, current - start));
}

void Lexer::addToken(TokenType type, const std::string& text) {
    tokens.push_back({type, text, startLine, startColumn});
}