#pragma once
#include "song.h"
#include <iostream>
using namespace std;

class MaxHeap {
    song** arr;
    int maxSize;
    int currentSize;

    void heapifyUp(int index);
    void heapifyDown(int index);
    int getParent(int i);
    int getLeft(int i);
    int getRight(int i);

public:
    MaxHeap(int size);
    ~MaxHeap();
    void insert(song* s);
    song* extractMax();
    song* getMax();
    void resize();
    void display();
    bool isEmpty();
    void buildHeap();
};  

MaxHeap::MaxHeap(int size) {
    maxSize = size;
    currentSize = 0;
    arr = new song * [size];
}

MaxHeap::~MaxHeap() {
    delete[] arr;
}

int MaxHeap::getParent(int i) {
    return (i - 1) / 2;
}

int MaxHeap::getLeft(int i) {
    return 2 * i + 1;
}

int MaxHeap::getRight(int i) {
    return 2 * i + 2;
}

bool MaxHeap::isEmpty() {
    return currentSize == 0;
}

void MaxHeap::heapifyUp(int index) {
    while (index > 0 && arr[index]->count > arr[getParent(index)]->count) {
        swap(arr[index], arr[getParent(index)]);
        index = getParent(index);
    }
}

void MaxHeap::heapifyDown(int index) {
    int largest = index;
    int left = getLeft(index);
    int right = getRight(index);

    if (left < currentSize && arr[left]->count > arr[largest]->count)
        largest = left;

    if (right < currentSize && arr[right]->count > arr[largest]->count)
        largest = right;

    if (largest != index) {
        swap(arr[index], arr[largest]);
        heapifyDown(largest);
    }
}

void MaxHeap::insert(song* s) {
    if (currentSize == maxSize)
        resize();

    arr[currentSize] = s;
    heapifyUp(currentSize);
    currentSize++;
}

void MaxHeap::resize() {
    int newSize = maxSize * 2;
    song** newArr = new song * [newSize];

    for (int i = 0; i < currentSize; i++)
        newArr[i] = arr[i];

    delete[] arr;
    arr = newArr;
    maxSize = newSize;
}

song* MaxHeap::extractMax() {
    if (isEmpty()) {
        cout << "Heap is empty\n";
        return nullptr;
    }

    song* maxSong = arr[0];
    arr[0] = arr[currentSize - 1];
    currentSize--;
    heapifyDown(0);

    return maxSong;
}

song* MaxHeap::getMax() {
    if (isEmpty())
        return nullptr;

    return arr[0];
}

void MaxHeap::display() {
    cout << "Top Songs by Play Count:\n";
    for (int i = 0; i < currentSize; i++) {
        cout << i + 1 << ". " << arr[i]->name
            << " | Count: " << arr[i]->count
            << " | Length: " << arr[i]->length << endl;
    }
}

void MaxHeap::buildHeap() {
    for (int i = currentSize / 2 - 1; i >= 0; i--) {
        heapifyDown(i);
    }
}
