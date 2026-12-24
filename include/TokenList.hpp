#pragma once
#include <string>
enum class TokenType
{
    PLUS,
    MINUS,
    STAR,
    SLASH,
    LPAREN, RPAREN,
    LBRACKET, RBRACKET,
    LBRACE, RBRACE,
    DOT,
    SEMICOLON,
    COMMA,
    PERCENT,
    EQUAL, EQUAL_EQUAL,
    LESS, LESS_EQUAL,
    GREATER , GREATER_EQUAL,
    BANG, BANG_EQUAL,
   

    INT_LITERAL,
    FLOAT_LITERAL,
    STRING_LITERAL,
    CHAR_LITERAL,
    IDENTIFIER,
    COMMENT,

    WENN,
    SONST,
    SOLANGE,
    FUER,
    SEI,
    MUT,
    ZEIG,
    FUNKTION,
    WEITER,
    ABBRUCH,
    IN,
    BIS,
    WAHR,
    FALSCH,
    UND,
    ODER,
    INDEX,
    SCHRITT,
    ZURUECK,
    NICHT,

    END_OF_FILE,
    ERR

};

struct Token
{
    int line;
    std::string lexeme;
    TokenType type;
    Token(int line , std::string lexeme , TokenType type): line(line), lexeme(lexeme), type(type){}
};

inline static const char* toString(TokenType type)
{
    
    switch (type)
    {
    case TokenType::PLUS:  return "PLUS";
    case TokenType::MINUS: return "MINUS"; 
    case TokenType::STAR: return "STAR";
    case TokenType::SLASH: return "SLASH";
    case TokenType::LPAREN:  return "LPAREN";
    case TokenType::RPAREN: return "RPAREN";
    case TokenType::LBRACKET: return "LBRACKET" ;
    case TokenType::RBRACKET: return "RBRACKET" ;
    case TokenType::RBRACE: return "RBRACE";
    case TokenType::LBRACE: return "LBRACE" ;
    case TokenType::DOT: return "DOT" ;
    case TokenType::SEMICOLON: return "SEMICOLON";
    case TokenType::COMMA: return "COMA";
    case TokenType::PERCENT: return "PERCENT" ;
    case TokenType::EQUAL: return "EQUAL";
    case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
    case TokenType::LESS: return "LESS";
    case TokenType::LESS_EQUAL: return "LESS_EQUAL";
    case TokenType::GREATER: return "GREATER" ;
    case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
    case TokenType::BANG: return "BANG";
    case TokenType::BANG_EQUAL: return "BANG_EQUAL" ;

    case TokenType::INT_LITERAL: return "INT_LITERAL" ;
    case TokenType::FLOAT_LITERAL: return "FLOAT_LITERAL";
    case TokenType::STRING_LITERAL: return "STRING_LITERAL";
    case TokenType::CHAR_LITERAL: return "CHAR_LITERAI";
    case TokenType::IDENTIFIER: return "IDENTIFIER";
    case TokenType::COMMENT: return "COMMENT";

    case TokenType::WENN: return "WENN" ;
    case TokenType::SONST: return "SONST";
    case TokenType::SOLANGE: return "SOLANGE";
    case TokenType::FUER: return "FUER";
    case TokenType::SEI: return "SEI";
    case TokenType::MUT: return "MUT";
    case TokenType::ZEIG: return "ZEIG";
    case TokenType::FUNKTION: return "FUNKTION";
    case TokenType::WEITER: return "WEITER";
    case TokenType::ABBRUCH: return "ABBRUCH";
    case TokenType::IN: return "IN";
    case TokenType::BIS: return "BIS";
    case TokenType::WAHR: return "WAHR";
    case TokenType::FALSCH: return "FALSCH";
    case TokenType::UND: return "UND";
    case TokenType::ODER: return "ODER";
    case TokenType::INDEX: return "INDEX";
    case TokenType::SCHRITT: return "SCHRITT";
    case TokenType::ZURUECK: return "ZURUECK";
    case TokenType::NICHT: return "NICHT";

    case TokenType::END_OF_FILE: return "EOF" ;
    case TokenType::ERR: return "ERROR" ;
    default:
        return "?";
    }
}