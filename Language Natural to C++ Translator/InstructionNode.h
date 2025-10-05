#pragma once
#include <iostream>
class InstructionNode {
private:
    InstructionNode* next;
    int priority;
    std::string original;
    std::string type;
public:
    InstructionNode(int priority, std::string original, std::string type);
    void setNext(InstructionNode* next);
    InstructionNode* getNext();
    void setPriority(int priority);
    int getPriority(); 
    std::string getOriginal();
    std::string getType();
};