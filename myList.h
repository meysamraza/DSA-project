#pragma once
#include"List.h"
using namespace std;

template <class T>
class myDLL : public LinkedList<T> {
public:
    void insertAtTail(T);
    void insertAtHead(T);
    void displayFromHead();
    void displayFromTail();
    bool isEmpty();
    int deleteFromTail();
    int deleteFromHead();
    bool deleteValue(string name);
    T getAt(int index);
    T getNextSong(string currentName);
    T getPrevSong(string currentName);
    int getSize();
};

template <class T>
T myDLL<T>::getNextSong(string currentName) {
    T temp = LinkedList<T>::head;
    while (temp != nullptr) {
        if (temp->name == currentName) {
            return temp->next;
        }
        temp = temp->next;
    }
    return nullptr;
}

template <class T>
T myDLL<T>::getPrevSong(string currentName) {
    T temp = LinkedList<T>::head;
    while (temp != nullptr) {
        if (temp->name == currentName) {
            return temp->prev;
        }
        temp = temp->next;
    }
    return nullptr;
}


template <class T>
bool myDLL<T>::isEmpty() {
    return LinkedList<T>::head == nullptr;
}

template <class T>
void myDLL<T>::insertAtTail(T node) {
    node->next = nullptr;
    node->prev = nullptr;

    if (LinkedList<T>::head == nullptr) {
        LinkedList<T>::head = LinkedList<T>::tail = node;
    }
    else {
        node->prev = LinkedList<T>::tail;
        LinkedList<T>::tail->next = node;
        LinkedList<T>::tail = node;
    }
}

template <class T>
void myDLL<T>::insertAtHead(T node) {
    node->next = nullptr;
    node->prev = nullptr;

    if (LinkedList<T>::head == nullptr) {
        LinkedList<T>::head = LinkedList<T>::tail = node;
    }
    else {
        node->next = LinkedList<T>::head;
        LinkedList<T>::head->prev = node;
        LinkedList<T>::head = node;
    }
}

template <class T>
void myDLL<T>::displayFromHead() {
    T temp = LinkedList<T>::head;
    while (temp != nullptr) {
        cout << temp->name << " (" << temp->length << " mins, " << temp->count << " plays)" << endl;
        temp = temp->next;
    }
}

template <class T>
void myDLL<T>::displayFromTail() {
    T temp = LinkedList<T>::tail;
    while (temp != nullptr) {
        cout << temp->name << " (" << temp->length << " mins, " << temp->count << " plays)" << endl;
        temp = temp->prev;
    }
}

template <class T>
int myDLL<T>::getSize() {
    int count = 0;
    T temp = LinkedList<T>::head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

template <class T>
T myDLL<T>::getAt(int index) {
    int count = 0;
    T temp = LinkedList<T>::head;
    while (temp != nullptr && count < index) {
        temp = temp->next;
        count++;
    }
    return temp;
}

template <class T>
bool myDLL<T>::deleteValue(string name) {
    if (isEmpty()) return false;

    T temp = LinkedList<T>::head;

    while (temp != nullptr) {
        if (temp->name == name) {
            if (temp == LinkedList<T>::head && temp == LinkedList<T>::tail) {
                LinkedList<T>::head = LinkedList<T>::tail = nullptr;
            }
            else if (temp == LinkedList<T>::head) {
                LinkedList<T>::head = temp->next;
                LinkedList<T>::head->prev = nullptr;
            }
            else if (temp == LinkedList<T>::tail) {
                LinkedList<T>::tail = temp->prev;
                LinkedList<T>::tail->next = nullptr;
            }
            else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
            }
            delete temp;
            return true;
        }
        temp = temp->next;
    }
    return false;
}

template <class T>
int myDLL<T>::deleteFromHead() {
    if (isEmpty()) return -1;

    T temp = LinkedList<T>::head;
    int count = temp->count;

    if (LinkedList<T>::head == LinkedList<T>::tail) {
        LinkedList<T>::head = LinkedList<T>::tail = nullptr;
    }
    else {
        LinkedList<T>::head = temp->next;
        LinkedList<T>::head->prev = nullptr;
    }

    delete temp;
    return count;
}

template <class T>
int myDLL<T>::deleteFromTail() {
    if (isEmpty()) return -1;

    T temp = LinkedList<T>::tail;
    int count = temp->count;

    if (LinkedList<T>::head == LinkedList<T>::tail) {
        LinkedList<T>::head = LinkedList<T>::tail = nullptr;
    }
    else {
        LinkedList<T>::tail = temp->prev;
        LinkedList<T>::tail->next = nullptr;
    }

    delete temp;
    return count;
}
