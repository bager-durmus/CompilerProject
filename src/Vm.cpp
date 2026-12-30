#include "Vm.hpp"
#include "ByteCode.hpp"
#include <iostream>
#include <vector>

void Vm::push(int elem)
{
    stack.push_back(elem);
}

int Vm::pop()
{   
    if(stack.empty())
    {
        throw std::runtime_error("Stack ist leer!");
    }
    int val = stack.back();
    stack.pop_back();
    return val;
}

void Vm::run(const std::vector<Instruction> &instr)
{
    for(auto it : instr)
    {
        switch(it.code)
        {
            case(OpCode::PUSH): 
            push(it.val);
            break;
            case(OpCode::PRINT):
            std::cout<<pop()<<std::endl;;
          
            break;
            case(OpCode::ADD):{
            int sum = pop() + pop();
            push(sum);
            break;
            }
            case(OpCode::MUL):{
            int mul = pop() * pop();
            push(mul);
            break;
            }
            case (OpCode::SUB):{
            int sub = -pop() + pop();
            push(sub);
            break;
            }
            case (OpCode::DIV):{
            int divisor = pop();
            if(divisor == 0 ){throw std::runtime_error("0 divison Error");}
            int dividend = pop();
            int div = dividend / divisor;
            push(div);
            break;
            }
            case (OpCode::LOAD):
            if(it.val >= values.size()){throw std::runtime_error("Val err in VM");}
            push(values[it.val]);
            break;
            case (OpCode::STORE):
            if(it.val == values.size())
            {
                values.push_back(pop());
            }
            else
            {
                values[it.val] = pop();
            }
            break;
        }
    }
}