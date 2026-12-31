#pragma once
#include "TokenList.hpp"
#include <memory>
#include <vector>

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

struct VaribaleExpr : Expr
{
    int slot = -1;
    std::string name;
    VaribaleExpr(std::string name): name(name){}
};




struct ZeigStmt : Stmt
{
    std::unique_ptr<Expr> expr;
    ZeigStmt(std::unique_ptr<Expr> expr): expr(std::move(expr)){}
};

struct SeiStmt : Stmt
{
    bool isMut;
    std::string name;
    int slot = -1;
    std::unique_ptr<Expr> expr; 
    SeiStmt(bool isMut , std::string name , std::unique_ptr<Expr> expr):
            isMut(isMut) , name(name), expr(std::move(expr)){}
};

struct AssignStmt : Stmt
{
    int slot = -1;
    std::string name;
    std::unique_ptr<Expr> expr;
    AssignStmt(std::string name, std::unique_ptr<Expr> expr) : name(name) , expr(std::move(expr)){}
};

struct IfStmt : Stmt
{
    std::unique_ptr<Expr> expr;
    std::unique_ptr<Stmt> elseBranch;
    std::unique_ptr<Stmt> thenBranch;
    

    IfStmt(std::unique_ptr<Expr> expr ,std::unique_ptr<Stmt> elseBranch, std::unique_ptr<Stmt> thenBranch )
    : expr(std::move(expr)) , elseBranch(std::move(elseBranch)), thenBranch(std::move(thenBranch)){}
};

struct BlockStmt : Stmt
{
    std::vector<std::unique_ptr<Stmt>> body;
    BlockStmt(std::vector<std::unique_ptr<Stmt>> body) : 
        body(std::move(body)){}
};
