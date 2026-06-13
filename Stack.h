#ifndef STACK_H
#define STACK_H

#include "LinkedList.h"

template<class T>
class Stack
{
    LinkedList<T> arr;
    int top;

public:

    Stack()
    {
        top = -1;
    }

    void push(T value)
    {
        arr.insertFront(value);
        top++;
    }

    T pop()
    {
        if (top == -1)
            return T();

        top--;

        return arr.removeFront();
    }

    T peek()
    {
        return arr.getHead();
    }

    bool isEmpty()
    {
        return top == -1;
    }
};

#endif