#pragma once
#include"stack.h"
template <class T>
class myStack : public Stack<T>
{
public:
    myStack(int size);
    void push(T value) override;
    T pop() override;
    T top() override;
    bool isEmpty() override;
    bool isFull() override;
    void display();
};

template <class T>
myStack<T>::myStack(int size) : Stack<T>(size) {}

template <class T>
bool myStack<T>::isEmpty()
{
    return this->currentSize == 0;
}

template <class T>
bool myStack<T>::isFull()
{
    return this->currentSize == this->maxSize;
}

template <class T>
void myStack<T>::push(T value)
{
    if (isFull())
        cout << "Stack is Full\n";
    else
        this->arr[this->currentSize++] = value;
}

template <class T>
T myStack<T>::pop()
{
    if (isEmpty())
    {
        cout << "Stack is Empty\n";
        return nullptr;
    }

    return this->arr[--this->currentSize];
}

template <class T>
T myStack<T>::top()
{
    if (isEmpty())
    {
        cout << "Stack is Empty\n";
        return nullptr;
    }

    return this->arr[this->currentSize - 1];
}

template <class T>
void myStack<T>::display()
{
    cout << "\nStack Contents:\n";
    for (int i = this->currentSize - 1; i >= 0; i--)
        cout << i + 1 << ". " << this->arr[i]->name << endl;
}
