#include <iostream>
#include "Lexer.hpp"
#include <string>

int main()
{
    std::string source = "(+-*/);\n zeig";
    Lexer lexer(source);
    std::vector<Token> tokens;
    tokens = lexer.scanTokens();
    std::cout<<"### TEST1 ###"<<std::endl;
    for(size_t i = 0 ; i < tokens.size() ; i++)
    {
        std::cout<<toString(tokens[i].type)<<" : "<<tokens[i].lexeme<<std::endl;
    }
    std::string source1 = "sei @";
    Lexer lexer1(source1); 
    std::vector<Token> tokens1;
    std::cout<<"### TEST2 ###"<<std::endl;
    tokens1 = lexer1.scanTokens();
    

    for(size_t i = 0 ; i < tokens.size() ; i++)
    {
        std::cout<<toString(tokens1[i].type)<<" : "<<tokens1[i].lexeme<<std::endl;
    }



    return EXIT_SUCCESS;
}