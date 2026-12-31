#pragma once
#include "Ast.hpp"
#include <vector>
#include <unordered_map>

struct Symbol
{
    bool isMutable;
    int slot;
    Symbol(bool isMutable , int slot) : isMutable(isMutable) , slot(slot){}
};



class SemanticAnalyzer
{
    private: 
    int nextSlot = 0;
    std::unordered_map<std::string , Symbol> symbols;
    void checkStmt( Stmt* s);
    void checkExpr( Expr* e);

    public:
    void analyze(const std::vector<std::unique_ptr<Stmt>> &statements);

};

