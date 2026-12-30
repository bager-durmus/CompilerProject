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
    Parser parser(tokens);
    std::vector<std::unique_ptr<Stmt>> statements;
    statements = parser.parse(); 
    CodeGenerator generator;
    Vm vm;
    SemanticAnalyzer sm;
    sm.analyze(statements);
std::vector<Instruction> instr = generator.generate(statements);
    for(const auto & i : instr)
    {
        std::cout<<toString(i.code)<<" : "<<i.val<<std::endl;
    }
    
    
    
    vm.run(instr);

    //for(const auto& it : tokens)
    //{
      //  std::cout<<toString(it.type)<<" : "<<it.lexeme<<std::endl;

    //}

    return EXIT_SUCCESS;
}