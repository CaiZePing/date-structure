#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define INITIAL_CAPACITY 50

typedef int ElemType;

typedef struct Queue {
    ElemType* date;
    uint32_t capacity;
    uint32_t head, tail;
    uint32_t size; // 这边增加 size 是为了边界检测简单
} Queue;


// 初始化
bool InitQueue(Queue& q);

// 判断是否为空
bool isEmpty(const Queue& q);

// 入队
bool EnQueue(Queue& q,ElemType elem);

// 出队
bool DeQueue(Queue& q, ElemType& elem);

// 首元素
bool GetHead(const Queue& q, ElemType& elem);

// 销毁 Queue
void DestroyQueue(Queue& q);

// 额外：展示队列
void QueueShow(const Queue& q);