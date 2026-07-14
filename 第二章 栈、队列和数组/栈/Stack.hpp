#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define INITIAL_CAPACITY 50

typedef int ElemType;

typedef struct Stack {
    ElemType* data;
    uint32_t capacity;    // 当前的容量
    int top;         // 栈顶元素的索引
} Stack;

// 初始化
void InitStack(Stack& stack);

// 是否为空
bool IsEmpty(const Stack& stack);

// 入栈
bool Push(Stack& stack, ElemType value);

// 出栈
bool Pop(Stack& stack, ElemType& value);

// 获取栈顶元素
bool GetTop(const Stack& stack, ElemType& value);

// 销毁栈
void DestroyStack(Stack& stack);

// 额外：展示栈
void StackShow(const Stack& stack);