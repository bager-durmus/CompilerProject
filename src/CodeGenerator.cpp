#include "CodeGenerator.hpp"

OpCode CodeGenerator::typeToCode(TokenType type)
{
    switch (type)
    {
    case  TokenType::PLUS: return OpCode::ADD;  
    case TokenType::MINUS: return OpCode::SUB;
    case TokenType::SLASH: return OpCode::DIV;
    case TokenType::STAR: return OpCode::MUL;
    default:
    throw std::runtime_error("Error : ungultig Operator");
    }
}

void CodeGenerator::genExpr(const Expr* e)
{
    if(auto c = dynamic_cast<const NumberExpr*>(e))
    {
        instructions.push_back(Instruction(OpCode::PUSH , c->val));
    }
    else if(auto c = dynamic_cast<const BinaryExpr*>(e))
    {
        genExpr(c->left.get());
        genExpr(c->right.get());
        instructions.push_back(Instruction(typeToCode(c->op) , 0));
    }
    else if(auto c = dynamic_cast<const VaribaleExpr*>(e))
    {
        instructions.push_back(Instruction(OpCode::LOAD , c->slot));
    }
}

void CodeGenerator::genStmt(const Stmt* s)
{
    if(auto c = dynamic_cast<const ZeigStmt*>(s))
    {
        genExpr(c->expr.get());
        instructions.push_back(Instruction(OpCode::PRINT, 0)); 
    }
    else if(auto c = dynamic_cast<const SeiStmt*>(s))
    {
        genExpr(c->expr.get());
        instructions.push_back(Instruction(OpCode::STORE , c->slot));
    }
    else if(auto c = dynamic_cast<const AssignStmt*>(s))
    {
        genExpr(c->expr.get());
        instructions.push_back(Instruction(OpCode::STORE , c->slot));
    }
    
}

std::vector<Instruction> CodeGenerator::generate(const std::vector<std::unique_ptr<Stmt>>& statements)
{
    for(const auto& s : statements)
    {
        genStmt(s.get());
    }
    return instructions;
}