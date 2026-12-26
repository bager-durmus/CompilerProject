#include <iostream>
#include "Lexer.hpp"
#include "Ast.hpp"
#include "Parser.hpp"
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
    std::string source = "zeig 2 +  3 );";
    Lexer lexer(source);
    Parser parser(lexer.scanTokens());
    std::vector<std::unique_ptr<Stmt>> statements;
    statements = parser.parse(); 
    for(size_t i = 0 ; i < statements.size() ; i++)
    {
        auto z = dynamic_cast<const ZeigStmt*>(statements[i].get());
        if(z)
        {
            printExpr(z->expr.get());
        }
       
    }


    return EXIT_SUCCESS;
}