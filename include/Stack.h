#ifndef STACK_H
#define STACK_H

#include "Cell.h"
#include <iostream>
using namespace std;

class Stack {
private:
    struct Node {
        Cell* data;
        Node* next;
    };

    Node* top;
    int size;

public:
    Stack();
    ~Stack();

    void push(Cell* value);
    Cell* pop();
    Cell* Top() const;
    bool empty() const;
};

#endif // STACK_H
