#include "Stack.hpp"

// 初始化
void InitStack(Stack& stack) {
    stack.data = (ElemType*)malloc(INITIAL_CAPACITY * sizeof(ElemType));
    stack.capacity = INITIAL_CAPACITY;
    stack.top = -1;
}

// 是否为空
bool IsEmpty(const Stack& stack) {
    return stack.top == -1;
}

// 入栈
bool Push(Stack& stack, ElemType value) {
    if (stack.top == stack.capacity - 1) {
        // 扩容
        size_t newCapacity = stack.capacity * 2;
        ElemType* newData = (ElemType*)realloc(stack.data, newCapacity * sizeof(ElemType));
        if (newData == nullptr) {
            return false; // 内存分配失败
        }
        stack.data = newData;
        stack.capacity = newCapacity;
    }
    stack.top++;
    stack.data[stack.top] = value;
    return true;
}

// 出栈
bool Pop(Stack& stack, ElemType& value) {
    if (stack.top == -1) {
        return false;
    }
    value = stack.data[stack.top];
    stack.top--;
    if (stack.top < stack.capacity / 4 && stack.capacity > INITIAL_CAPACITY) {
        // 缩容
        size_t newCapacity = stack.capacity / 2;
        ElemType* newData = (ElemType*)realloc(stack.data, newCapacity * sizeof(ElemType));
        if (newData != nullptr) {
            stack.data = newData;
            stack.capacity = newCapacity;
        }
    }
    return true;
}

// 获取栈顶元素
bool GetTop(const Stack& stack, ElemType& value) {
    if (stack.top == -1) {
        return false;
    }
    value = stack.data[stack.top];
    return true;
}

// 销毁栈
void DestroyStack(Stack& stack) {
    free(stack.data);
    stack.data = nullptr;
    stack.capacity = 0;
    stack.top = -1;
}

// 额外：展示栈
void StackShow(const Stack& stack) {
    printf("=== stack ===\n");
    for (int i = 0; i <= stack.top; i++) {
        printf("%d\n",stack.data[i]);
    }
    printf("=== stack ===\n");
}