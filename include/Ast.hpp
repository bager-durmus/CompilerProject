#pragma once
#include "TokenList.hpp"
#include <memory>

struct Expr
{
    virtual ~Expr() = default;
};

struct Stmt
{
    virtual ~Stmt() = default;
};

struct NumberExpr : Expr
{
    int val;

    NumberExpr(int val): val(val){}
};

struct BinaryExpr : Expr
{
    std::unique_ptr<Expr> left;
    TokenType op;
    std::unique_ptr<Expr> right;

    BinaryExpr(std::unique_ptr<Expr> left , TokenType op ,std::unique_ptr<Expr>right)
        : left(std::move(left)) , op(op), right(std::move(right)){}
};

struct ZeigStmt : Stmt
{
    std::unique_ptr<Expr> expr;
    ZeigStmt(std::unique_ptr<Expr> expr): expr(std::move(expr)){}
};
