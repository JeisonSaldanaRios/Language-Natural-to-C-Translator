#include "Stack.h"
using namespace std;

Stack::Stack(int size) {
    capacity = size;
    arr = new string[capacity];
    topIndex = -1;
}

Stack::~Stack() {
    delete[] arr;
}

void Stack::push(string value) {
    if (topIndex == capacity - 1) {
        cout << "Error: Stack overflow\n";
        return;
    }
    arr[++topIndex] = value;
}

string Stack::pop() {
    if (isEmpty()) {
        cout << "Error: Stack underflow\n";
        return "";
    }
    return arr[topIndex--];
}

string Stack::top() {
    if (isEmpty()) {
        cout << "Error: Stack is empty\n";
        return "";
    }
    return arr[topIndex];
}

bool Stack::isEmpty() {
    return topIndex == -1;
}

int Stack::size() {
    return topIndex + 1;
}
