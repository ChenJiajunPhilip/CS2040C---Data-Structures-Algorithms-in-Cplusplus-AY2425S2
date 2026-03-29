#pragma once
#include <math.h>
#include <iostream>
using namespace std;

#define DEFAULTHEAPSIZE 1023
template <class T>
class Heap {
protected:
    T* _heap;
    int _size; // Added to track current number of elements
    void bubbleUp(int index);
    void bubbleDown(int index);
public:
    Heap() {
        _heap = new T[DEFAULTHEAPSIZE];
        _size = 0;  // Initialize size to 0
    }
    int size() const {
        return _size;
    }
    bool empty() const {
        return _size == 0;
    }
    void insert(const T&);
    T extractMax();
    T peekMax() const;
    void printHeapArray() const;
    void printTree() const;
    void changeKey(const T& from, const T& to);
    void deleteItem(const T&);
    ~Heap() { delete[] _heap; };
};
template <class T>
void Heap<T>::bubbleUp(int index) {
    int parent = (index - 1) / 2;
    while (index > 0 && _heap[index] > _heap[parent]) {
        // Swap with parent
        T temp = _heap[index];
        _heap[index] = _heap[parent];
        _heap[parent] = temp;
        // Move up the tree
        index = parent;
        parent = (index - 1) / 2;
    }
}
template <class T>
void Heap<T>::bubbleDown(int index) {
    while (true) {
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;
        int largest = index;
        // Find the largest among current node and its children
        if (leftChild < _size && _heap[leftChild] > _heap[largest]) {
            largest = leftChild;
        }
        if (rightChild < _size && _heap[rightChild] > _heap[largest]) {
            largest = rightChild;
        }
        // If the current node is already the largest, stop
        if (largest == index) {
            break;
        }
        // Swap with the largest child
        T temp = _heap[index];
        _heap[index] = _heap[largest];
        _heap[largest] = temp;
        // Move down the tree
        index = largest;
    }
}
template <class T>
void Heap<T>::insert(const T& item) {
    if (_size >= DEFAULTHEAPSIZE) {
        throw std::overflow_error("Heap is full");
    }
    // Insert at the end
    _heap[_size] = item;
    bubbleUp(_size);
    _size++;
}
template <class T>
T Heap<T>::extractMax() {
    if (_size <= 0) {
        throw std::out_of_range("Heap is empty");
    }
    // Store the max element to return
    T maxItem = _heap[0];
    // Replace root with last element
    _heap[0] = _heap[_size - 1];
    _size--;
    bubbleDown(0);
    return maxItem;
}
template <class T>
T Heap<T>::peekMax() const {
    if (_size <= 0) {
        throw std::out_of_range("Heap is empty");
    }
    return _heap[0];
}
template <class T>
void Heap<T>::printHeapArray() const {
    for (int i = 0; i < size(); i++) {
        cout << _heap[i] << " ";
    }
    cout << endl;
}
template <class T>
void Heap<T>::changeKey(const T& from, const T& to) {
    if (_size == 0) {
        throw std::out_of_range("Heap is empty");
    }
    int index = -1;
    for (int i = 0; i < _size; i++) {
        if (_heap[i] == from) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        throw std::out_of_range("Element not found");
    }
    // Replace the element
    _heap[index] = to;
    // If new key is greater, bubble up
    if (to > from) {
        bubbleUp(index);
    }
    // If new key is smaller, bubble down
    else if (to < from) {
        bubbleDown(index);
    }
}
template <class T>
void Heap<T>::deleteItem(const T& x) {
    if (_size == 0) {
        throw std::out_of_range("Heap is empty");
    }
    int index = -1;
    for (int i = 0; i < _size; i++) {
        if (_heap[i] == x) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        throw std::out_of_range("Element not found");
    }
    // Replace with the last element
    _heap[index] = _heap[_size - 1];
    _size--;
    // Determine whether to bubble up or down
    if (index > 0) {
        int parent = (index - 1) / 2;
        if (_heap[index] > _heap[parent]) {
            bubbleUp(index);
            return;
        }
    }
    bubbleDown(index);
}
template <class T>
void Heap<T>::printTree() const {
    int parity = 0;
    if (size() == 0) return;
    int space = pow(2, 1 + (int)log2f(size())), i;
    int nLevel = (int)log2f(size()) + 1;
    int index = 0, endIndex;
    int tempIndex;
    for (int l = 0; l < nLevel; l++) {
        index = 1;
        parity = 0;
        for (i = 0; i < l; i++) index *= 2;
        endIndex = index * 2 - 1;
        index--;
        tempIndex = index;
        while (index < size() && index < endIndex) {
            for (i = 0; i < space - 1; i++) cout << " ";
            if (index == 0)
                cout << "|";
            else if (parity)
                cout << "\\";
            else
                cout << "/";
            parity = !parity;
            for (i = 0; i < space; i++) cout << " ";
            index++;
        }
        cout << endl;
        index = tempIndex;
        while (index < size() && index < endIndex) {
            for (i = 0; i < (space - 1 - ((int)log10(_heap[index]))); i++)
                cout << " ";
            cout << _heap[index];
            for (i = 0; i < space; i++) cout << " ";
            index++;
        }
        cout << endl;
        space /= 2;
    }
}