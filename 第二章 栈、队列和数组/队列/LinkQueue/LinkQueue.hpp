#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct Node {
    ElemType date;
    struct Node* next;
} Node;

struct Queue {
    Node* head;
    Node* tail;
};

// 初始化
void InitQueue(Queue& q);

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