#pragma once 
#include "ByteCode.hpp"
#include <vector>
#include "Ast.hpp"
class CodeGenerator
{
    private: 
    std::vector<Instruction> instructions;
    void genStmt(const Stmt* s);
    void genExpr(const Expr* e);
    OpCode typeToCode(TokenType type);

    public:
    std::vector<Instruction> generate(const std::vector<std::unique_ptr<Stmt>>& statements);
   
};