#include <iostream>
#include "Lexer.hpp"
#include "Ast.hpp"
#include "Parser.hpp"
#include "CodeGenerator.hpp"
#include "Vm.hpp"
#include "SemanticAnalyzer.hpp"
#include <string>
#include <fstream>
#include <sstream>

void printExpr(const Expr* e)
{
    if(auto c = dynamic_cast<const NumberExpr*>(e) )
    {
       
        std::cout<<c->val<<std::endl;
    }
    else if(auto c = dynamic_cast<const BinaryExpr*>(e))
    {
        std::cout<<"(";
        std::cout<<toString(c->op);
        std::cout<<" ";
        printExpr(c->left.get());
        std::cout<<" ";
        printExpr(c->right.get());
        std::cout<<")"<<std::endl;        
    }
    else if(auto c = dynamic_cast<const VaribaleExpr*>(e))
    {
        std::cout<<c->name;
    }

}

void printStmt(const Stmt* s)
{
    if(auto c = dynamic_cast<const ZeigStmt*>(s))
    {
        std::cout<<"zeig"<<std::endl;
        printExpr(c->expr.get());
    }
    else if(auto c = dynamic_cast<const SeiStmt*>(s))
    {
        std::cout<<"sei "<<c->name<<" ";
        printExpr(c->expr.get());
    }
    else if(auto c = dynamic_cast<const AssignStmt*>(s))
    {
        std::cout<<"assign "<<c->name<<std::endl;
        printExpr(c->expr.get());
    }
    else if(auto c = dynamic_cast<const IfStmt*>(s))
    {
        std::cout<<"wenn ";
        printExpr(c->expr.get());
        printStmt(c->thenBranch.get());
        std::cout<<"sonst "<<std::endl;
        printStmt(c->elseBranch.get());
    }
    else if (auto c = dynamic_cast<const BlockStmt*>(s))
    {
        std::cout<<"block"<<std::endl;
        for(size_t i = 0 ; i < c->body.size() ; i++)
        {
            printStmt(c->body[i].get());
        }
    }
}

int main(int argc , char* argv[])
{
    if(argc < 2){std::cerr<<"Usage: compiler <file>\n"; return 1;}
    std::ifstream file(argv[1]);
    if(!file){std::cerr<< "Cannot open file\n"; return 1;}

    std::stringstream buffer;
    buffer<<file.rdbuf();
    std::string source = buffer.str();

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();
     for(const auto& it : tokens)
{
        std::cout<<toString(it.type)<<" : "<<it.lexeme<<std::endl;

    }
    Parser parser(tokens);
    std::vector<std::unique_ptr<Stmt>> statements;
    statements = parser.parse(); 
    //CodeGenerator generator;
   // Vm vm;
   // SemanticAnalyzer sm;
    //sm.analyze(statements);
    //std::vector<Instruction> instr = generator.generate(statements);
    //for(const auto & i : instr)
    //{
    //    std::cout<<toString(i.code)<<" : "<<i.val<<std::endl;
    //}
   
    
    for(const auto& s : statements)
    {
        printStmt(s.get());
    }
    
    
   // vm.run(instr);



    return EXIT_SUCCESS;
}