#pragma once 
#include "ByteCode.hpp"
#include <vector>

class Vm
{
    private:
    std::vector<int> stack;
    std::vector<int> values;
    void push(int elem);
    int pop();
    
    public:
    void run(const std::vector<Instruction> &instr );
};