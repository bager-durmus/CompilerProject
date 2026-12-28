#include <iostream>
#include "Lexer.hpp"
#include "Ast.hpp"
#include "Parser.hpp"
#include "CodeGenerator.hpp"
#include <string>

void printExpr(const Expr* e)
{
    if(auto c = dynamic_cast<const NumberExpr*>(e) )
    {
       
        std::cout<<c->val;
    }
    else if(auto c = dynamic_cast<const BinaryExpr*>(e))
    {
        std::cout<<"(";
        std::cout<<toString(c->op);
        std::cout<<" ";
        printExpr(c->left.get());
        std::cout<<" ";
        printExpr(c->right.get());
        std::cout<<")";
    }

}

int main()
{
    std::string source = "zeig(20 / 2 * 5);";
    Lexer lexer(source);
    Parser parser(lexer.scanTokens());
    std::vector<std::unique_ptr<Stmt>> statements;
    statements = parser.parse(); 
    CodeGenerator generator;
    std::vector<Instruction> instr = generator.generate(statements);

    for(const auto & i : instr)
    {
        std::cout<<toString(i.code)<<" : "<<i.val<<std::endl;
    }


    return EXIT_SUCCESS;
}