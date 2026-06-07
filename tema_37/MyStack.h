#ifndef MYSTACK_H
#define MYSTACK_H

#include <iostream>
#include <stdexcept>

template <typename T>
class MyStack {
private:
    T* data;
    size_t capacity;
    size_t count;

    void resize();

public:
    MyStack();
    ~MyStack();

    bool isEmpty() const;
    T top() const;
    void push(const T& value);
    void pop();
    void show() const;
};
template <typename T>
MyStack<T>::MyStack() : data(nullptr), capacity(0), count(0) {}

template <typename T>
MyStack<T>::~MyStack() { delete[] data; }

template <typename T>
void MyStack<T>::resize() {
    capacity = (capacity == 0) ? 1 : capacity * 2;
    T* newData = new T[capacity];
    for (size_t i = 0; i < count; ++i)
        newData[i] = data[i];
    delete[] data;
    data = newData;
}

template <typename T>
bool MyStack<T>::isEmpty() const { return count == 0; }

template <typename T>
T MyStack<T>::top() const {
    if (isEmpty()) throw std::out_of_range("Stack is empty");
    return data[count - 1];
}

template <typename T>
void MyStack<T>::push(const T& value) {
    if (count == capacity) resize();
    data[count++] = value;
}

template <typename T>
void MyStack<T>::pop() {
    if (isEmpty()) throw std::out_of_range("Stack is empty");
    --count;
}

template <typename T>
void MyStack<T>::show() const {
    if (isEmpty()) {
        std::cout << "Stack is empty\n";
        return;
    }
    std::cout << "Stack (bottom -> top): ";
    for (size_t i = 0; i < count; ++i)
        std::cout << data[i] << " ";
    std::cout << std::endl;
}

#endif 