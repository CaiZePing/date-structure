#include <iostream>

#include "operation.hpp"

#define INITIAL_CAPACITY 50

template<class T>
Stack<T>::Stack() 
    : capacity(INITIAL_CAPACITY), top(-1){
    this->data = new(std::nothrow) T[this->capacity];
}

template<class T>
Stack<T>::Stack(uint32_t capacity)
    : capacity(capacity), top(-1){
    this->data = new(std::nothrow) T[this->capacity];
}

template<class T>
Stack<T>::~Stack() {
    delete[] this->data;
}

// 是否为空
template<class T>
bool Stack<T>::IsEmpty() {
    return this->top == -1;
}

// 入栈
template<class T>
bool Stack<T>::Push(T value) {
    if (this->top == this->capacity - 1) {
        // 扩容
        size_t newCapacity = this->capacity * 2;
        T* newData = new(std::nothrow) T[newCapacity];
        if (newData == nullptr) return false; // 内存分配失败 

        for (int i = 0; i <= this->top; i++) {
            newData[i] = this->data[i];
        }

        this->data = newData;
        this->capacity = newCapacity;
    }
    this->data[++this->top] = value;
    return true;
}

// 出栈
template<class T>
bool Stack<T>::Pop(T& value) {
    if (this->top == -1) return false;

    value = this->data[this->top];
    this->top--;
    if (this->top < this->capacity / 4 && this->capacity > INITIAL_CAPACITY) {
        // 缩容
        uint32_t newCapacity = this->capacity / 2;
        T* newData = (T*)realloc(this->data, newCapacity * sizeof(T));
        if (newData != nullptr) {
            this->data = newData;
            this->capacity = newCapacity;
        }
    }
    return true;
}

// 获取栈顶元素
template<class T>
bool Stack<T>::GetTop(T& value) {
    if (this->top == -1) return false;
    
    value = this->data[this->top];
    return true;
}

template<class T>
void Stack<T>::Show() {
    for(int i = 0; i < this->top; i++) {
        std::cout << this->data[i] << std::endl;
    }
}

template class Stack<int>;
template class Stack<char>;