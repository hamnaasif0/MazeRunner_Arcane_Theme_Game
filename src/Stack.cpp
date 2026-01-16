#include "Stack.h"

Stack::Stack(){
    top = nullptr;
    size = 0;
}

Stack::~Stack() {
    while (!empty()) {
        pop();
    }
}

void Stack::push(Cell* value) {
    Node* newNode = new Node{value, top};
    top = newNode;
    size++;
}

Cell* Stack::pop() {
    if (empty()) {
        throw runtime_error("Stack underflow: Attempt to pop from an empty stack");
    }

    Node* temp = top;
    Cell* data = top->data;
    top = top->next;
    delete temp;
    size--;
    return data;
}

Cell* Stack::Top() const {
    if (empty()) {
        throw runtime_error("Stack is empty: Cannot peek");
    }
    return top->data; // Return the top Cell without removing it
}

bool Stack::empty() const {
    return top == nullptr;
}
