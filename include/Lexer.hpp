#pragma once
#include <string>
#include <vector>
#include "TokenList.hpp"

class Lexer
{

    private:
    std::string source;
    std::vector<Token> tokens;
    size_t start = 0;
    size_t current = 0;
    int line = 1;

    public:
    bool isAtEnd();
    char advance();
    char peek();
    char peekNext();
    bool match(char expected);

    void scanToken();
    void addToken(TokenType type);
    void identifier();
    void number();
    void stringLiteral();
    void charLiteral();

    const std::vector<Token>& getTokens() const;
    Lexer(std::string source) : source(source){};
    std::vector<Token> scanTokens(); 
};