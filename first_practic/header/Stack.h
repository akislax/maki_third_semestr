#pragma once
#include <string>
struct SNode
{
    std::string a;
    SNode *next = nullptr;
};

class Stack
{
private:
    SNode *head = nullptr;

public:
    Stack();
    ~Stack();
    bool isEmptyStack() const;
    void push(const std::string &a);
    std::string pop();
    SNode* getHead() const;
};
