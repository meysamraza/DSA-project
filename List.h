#pragma once
#include"song.h"

template <class T>
class LinkedList {
protected:
    T head;
    T tail;
public:
    LinkedList();
    virtual void insertAtTail(T) = 0;
    virtual void insertAtHead(T) = 0;
    virtual void displayFromHead() = 0;
    virtual void displayFromTail() = 0;
    virtual bool isEmpty() = 0;
    virtual T getAt(int) = 0;
    virtual int getSize() = 0;
    virtual int deleteFromTail() = 0;
    virtual int deleteFromHead() = 0;
    virtual bool deleteValue(string) = 0;
};

template <class T>
LinkedList<T>::LinkedList() {
    head = nullptr;
    tail = nullptr;
}