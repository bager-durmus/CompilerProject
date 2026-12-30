#include "SemanticAnalyzer.hpp"

void SemanticAnalyzer::checkStmt( Stmt* s)
{
    if(auto c = dynamic_cast< SeiStmt*>(s))
    {
        if(symbols.contains(c->name))
        {
            throw std::runtime_error("Var is already defined");
        }
        Symbol sym(c->isMut , nextSlot);
        c->slot = nextSlot;
        nextSlot++;
        symbols.insert({c->name , sym}); 
    }
    else if(auto c = dynamic_cast< AssignStmt*>(s))
    {
        if(!symbols.contains(c->name))
        {
            throw std::runtime_error("Undefined variable");
        }
        else if(!(symbols.at(c->name).isMutable))
        {
            throw std::runtime_error("Var is immutable");
        }
        else
        {
            c->slot = symbols.at((c->name)).slot;
            checkExpr(c->expr.get());
        }
    }
    else if(auto c = dynamic_cast<ZeigStmt*>(s))
    {
        checkExpr(c->expr.get());
    }
}

void SemanticAnalyzer::checkExpr( Expr* e)
{
    if(auto c = dynamic_cast< VaribaleExpr*>(e))
    {
        if(!symbols.contains(c->name))
        {
            throw std::runtime_error("Undefined variable");
        }
        c->slot = symbols.at(c->name).slot;
       
    }
    else if(auto c = dynamic_cast< BinaryExpr*>(e))
    {
        checkExpr(c->left.get());
        checkExpr(c->right.get());
    }
}

void SemanticAnalyzer::analyze(const std::vector<std::unique_ptr<Stmt>>&statements)
{
    for(const auto& s: statements )
    {
        checkStmt(s.get());
    }
}