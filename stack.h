#pragma once
#include"song.h"

template <class T>
class Stack
{
protected:
    T* arr;
    int maxSize;
    int currentSize;

public:
    Stack(int size);
    virtual void push(T value) = 0;
    virtual T pop() = 0;
    virtual T top() = 0;
    virtual bool isEmpty() = 0;
    virtual bool isFull() = 0;
};

template <class T>
Stack<T>::Stack(int size)
{
    maxSize = size;
    currentSize = 0;
    arr = new T[size];
}