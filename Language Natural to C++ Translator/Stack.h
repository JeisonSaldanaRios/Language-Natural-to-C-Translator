#pragma once
#include <iostream>
class Stack {
private:
    std::string* arr;
    int capacity;
    int topIndex;

public:
    Stack(int size);
    ~Stack();
    void push(std::string value);
    std::string pop();
    std::string top();
    bool isEmpty();
    int size();
};
