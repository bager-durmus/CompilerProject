#pragma once
#include <vector>
#include <string>
#include <memory>
#include "TokenList.hpp"
#include "Ast.hpp"
class Parser
{
    private:
    std::vector<Token> tokens;
    int current = 0;
    Token previous();
    Token peek();
    bool isAtEnd();
    Token advance();
    bool check(TokenType type);
    bool match(TokenType type);
    Token consume(TokenType type , std::string message);

   

    std::unique_ptr<Expr> factor();
    std::unique_ptr<Expr> expression();
    std::unique_ptr<Expr> term();
    std::unique_ptr<Expr> comparison();
    std::unique_ptr<Expr> equality();

    std::unique_ptr<Stmt> statement();
    std::unique_ptr<Stmt> seiStatement();
    std::unique_ptr<Stmt> zeigStatement();
    std::unique_ptr<Stmt> assingStatement();
    std::unique_ptr<Stmt> ifStatement();
    std::unique_ptr<Stmt> blockStatement();

    public:
    std::vector<std::unique_ptr<Stmt>>  parse();
    Parser(std::vector<Token> tokens): tokens(tokens){}
};
