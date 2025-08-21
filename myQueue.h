#pragma once
#include"queue.h"

template <class T>
class myQueue : public Queue<T>
{
    int front;
    int rear;

public:
    myQueue(int size);
    void enqueue(T value) override;
    T dequeue() override;
    T peek() override;
    bool isEmpty() override;
    bool isFull() override;
    void display();
};

template <class T>
myQueue<T>::myQueue(int size) : Queue<T>(size)
{
    front = 0;
    rear = 0;
}

template <class T>
bool myQueue<T>::isEmpty()
{
    return this->currentSize == 0;
}

template <class T>
bool myQueue<T>::isFull()
{
    return this->currentSize == this->maxSize;
}

template <class T>
void myQueue<T>::enqueue(T value)
{
    if (isFull())
    {
        cout << "Queue is FULL\n";
        return;
    }

    this->arr[rear % this->maxSize] = value;
    rear++;
    this->currentSize++;
}

template <class T>
T myQueue<T>::dequeue()
{
    if (isEmpty())
    {
        cout << "Queue is Empty\n";
        return nullptr;
    }

    T value = this->arr[front % this->maxSize];
    front++;
    this->currentSize--;
    return value;
}

template <class T>
T myQueue<T>::peek()
{
    if (isEmpty())
    {
        cout << "Queue is Empty\n";
        return nullptr;
    }

    return this->arr[front % this->maxSize];
}

template <class T>
void myQueue<T>::display()
{
    cout << "\nQueue Contents:\n";
    for (int i = 0; i < this->currentSize; i++)
    {
        int index = (front + i) % this->maxSize;
        cout << i + 1 << ". " << this->arr[index]->name << endl;
    }
}
