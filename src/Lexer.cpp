#include <Lexer.hpp>
#include <string>
#include <iostream>
#include <unordered_map>


const std::unordered_map<std::string , TokenType> KEYWORDS =
{
    {"wenn", TokenType::WENN},
    {"sonst", TokenType::SONST},
    {"solange", TokenType::SOLANGE},
    {"fuer", TokenType::FUER},
    {"sei", TokenType::SEI},
    {"mut", TokenType::MUT},
    {"zeig", TokenType::ZEIG},
    {"funktion", TokenType::FUNKTION},
    {"weiter", TokenType::WEITER},
    {"abbruch", TokenType::ABBRUCH},
    {"in", TokenType::IN},
    {"bis", TokenType::BIS},
    {"wahr", TokenType::WAHR},
    {"falsch", TokenType::FALSCH},
    {"und", TokenType::UND},
    {"oder", TokenType::ODER},
    {"idx", TokenType::INDEX},
    {"schritt", TokenType::SCHRITT},
    {"zurueck", TokenType::ZURUECK},
    {"nicht", TokenType::NICHT}
};

bool Lexer::isAtEnd()
{
    return current >= source.size();
}

char Lexer::advance()
{
    
    return source[current++];
}

char Lexer::peek()
{
    if(isAtEnd()) return '\0';
    return source[current];
}

char Lexer::peekNext()
{
    if(current + 1 >= source.size()) return '\0';
    return source[current + 1];
}

bool Lexer::match(char expected)
{
    if(isAtEnd() || peek() != expected)
    {
        return false;
    }
    current++;
    return true;
}

void Lexer::addToken(TokenType type)
{
    std::string lexeme = source.substr(start  , current - start);
    tokens.push_back(Token(line , lexeme , type));
}

void Lexer::scanToken()
{
    char c = advance();

    switch (c)
    {
    case '+':
        addToken(TokenType::PLUS);
        break;
    case '-':
        addToken(TokenType::MINUS);
        break;
    case '/': if(match('/'))
    {
        while(!isAtEnd() && !match('\n'))
        {
            advance();
        }
        break;
    }
        addToken(TokenType::SLASH);
        break;
    case '.':
        addToken(TokenType::DOT);
        break;
    case '*':
        addToken(TokenType::STAR);
        break;
    case '=':
        match('=') ? addToken(TokenType::EQUAL_EQUAL) : addToken(TokenType::EQUAL);
        break;
    case '>': 
        match('=') ? addToken(TokenType::GREATER_EQUAL) : addToken(TokenType::GREATER);
        break;
    case '<': 
        match('=') ? addToken(TokenType::LESS_EQUAL) : addToken(TokenType::LESS);
        break;
    case '!':
        match('=') ? addToken(TokenType::BANG_EQUAL) : addToken(TokenType::BANG);
    case '\n':
        line++;
        break;
    case ';':
        addToken(TokenType::SEMICOLON);
        break;
    case '(':
        addToken(TokenType::LPAREN);
        break;
    case ')':
        addToken(TokenType::RPAREN);
        break;
    case '{':
        addToken(TokenType::LBRACE);
        break;
    case '}':
        addToken(TokenType::RBRACE);
        break;
    case '\r':
        break;
    case '\t':
        break;
    case ' ':
        break;
    default:
        if(std::isalpha(c) || c == '_')
        {
            identifier();
        }
        else if(std::isdigit(c))
        {
            number();
        }
        else
        {
            std::cout<<"Undefined Token at line -> "<<line<< " ("<< source[current-1]<<") "<<std::endl;
        }
        
        break;
    }
}

std::vector<Token> Lexer::scanTokens()
{
    while(!isAtEnd())
    {
        start = current;
        scanToken();
    }
    tokens.push_back(Token(line , "", TokenType::END_OF_FILE ));
    return tokens;
}

void Lexer::identifier()
{
    while(std::isalnum(peek()) || match('_') )
    {
        advance();
    }
    std::string idf = source.substr(start , current-start);
    auto it = KEYWORDS.find(idf);
    if(it != KEYWORDS.end())
    {
        addToken(it->second);
    }
    else
    {
        addToken(TokenType::IDENTIFIER);
    }
}

void Lexer::number()
{
    while(std::isdigit(peek()))
    {
        advance();
    }
    if(peek() == '.' && std::isdigit(peekNext()))
    {
        advance();
        while(std::isdigit(peek()))
        {
            advance();
        }
        addToken(TokenType::FLOAT_LITERAL);
    }
    else
    {
        addToken(TokenType::INT_LITERAL);
    }
}