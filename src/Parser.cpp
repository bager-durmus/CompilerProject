#include "Parser.hpp"
#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>
Token Parser::peek()
{
    return tokens[current];
}

Token Parser::previous()
{
    return tokens[current-1];
}

bool Parser::isAtEnd()
{
    return peek().type == TokenType::END_OF_FILE;
}

Token Parser::advance()
{
    if(!isAtEnd()) current++;
    return tokens[current-1];
}

bool Parser::check(TokenType type)
{
    return peek().type == type; 
}

bool Parser::match(TokenType type)
{
    if(peek().type == type)
    {
        current++;
        return true;
    }
    return false;
}

void Parser::consume(TokenType type, std::string message)
{
    if(peek().type == type)
    {
        current++;
    }
    else
    {
        throw std::runtime_error(message);
    }
}


std::unique_ptr<Expr> Parser::factor()
{
        
    if(match(TokenType::INT_LITERAL))
    {
        int val = std::stoi(previous().lexeme);
        return std::make_unique<NumberExpr> (val); 
       

    }
    else if(match(TokenType::LPAREN))
    {
        std::unique_ptr<Expr> val = expression();
        consume(TokenType::RPAREN , ("Error on line : " + std::to_string(tokens[current].line) + " RParen erwartet"));
        return val;
    }

    else
    {
        throw std::runtime_error("Error on line : " + std::to_string(tokens[current].line));
    }
  
}

std::unique_ptr<Expr> Parser::term()
{
    std::unique_ptr<Expr> left = factor();
    while(match(TokenType::STAR) || match(TokenType::SLASH))
    {
        
        TokenType op = previous().type;
        std::unique_ptr<Expr> right = factor();
        left = std::make_unique<BinaryExpr> (std::move(left) , op,std::move(right));
    }
    return left;
}

std::unique_ptr<Expr> Parser::expression()
{
    std::unique_ptr<Expr> left = term();
    while(match(TokenType::PLUS)|| match(TokenType::MINUS))
    {
        TokenType op = previous().type;
        std::unique_ptr<Expr> right = term();
        left = std::make_unique<BinaryExpr>(std::move(left) ,op , std::move(right));
    }
    return left;
}

std::unique_ptr<Stmt> Parser::statement()
{
    consume(TokenType::ZEIG , "Error zeig");
    consume(TokenType::LPAREN ,"Error parantheses");

    std::unique_ptr<Expr> expr = expression();

    consume(TokenType::RPAREN , "Error right parentheses");
    consume(TokenType::SEMICOLON , "Error semicolon");
    
    return std::make_unique<ZeigStmt> (std::move(expr));

}

 std::vector<std::unique_ptr<Stmt>> Parser::parse()
{
    std::vector<std::unique_ptr<Stmt>> statements;
    while(!isAtEnd())
    {
        std::unique_ptr<Stmt> stmt = statement();
        statements.push_back(std::move(stmt));
    }
    return statements;
}
