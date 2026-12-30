#pragma once 

enum class OpCode
{
    PUSH,
    ADD,
    MUL,
    SUB,
    DIV,
    PRINT,
    LOAD,
    STORE
};

struct  Instruction
{
    OpCode code;
    int val;
    Instruction(OpCode code, int val): code(code) , val(val){}
};

inline static const char* toString(OpCode code)
{
    switch (code)
    {
    case OpCode::PUSH: return "PUSH";      
    case OpCode::ADD: return "ADD";      
    case OpCode::MUL: return "MUL";      
    case OpCode::SUB: return "SUB";      
    case OpCode::DIV: return "DIV";
    case OpCode::PRINT: return "PRINT";  
    case OpCode::STORE: return "STORE";    
    case OpCode::LOAD: return "LOAD";    
    default:
        return "UNGULTIG";
    }
}