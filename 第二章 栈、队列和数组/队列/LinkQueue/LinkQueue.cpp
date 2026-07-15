#include "LinkQueue.hpp"

// 初始化
void InitQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
}

// 判断是否为空
bool isEmpty(const Queue& q) {
    return q.head == nullptr;
}

// 入队
bool EnQueue(Queue& q,ElemType elem) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(!newNode) return false;

    newNode->date = elem;
    if(!q.head) q.head = newNode;
    if(q.tail) q.tail->next = newNode;
    q.tail = newNode;
    
    return true;
}

// 出队
bool DeQueue(Queue& q, ElemType& elem) {
    if(isEmpty(q)) return false; // 若为空
    elem = q.head->date;
    Node* old = q.head;
    q.head = old->next;
    if(q.tail == old) q.tail = nullptr;
    free(old);
    return true;
}

// 首元素
bool GetHead(const Queue& q, ElemType& elem) {
    if(isEmpty(q)) return false;
    elem = q.head->date;
    return true;
}

// 销毁 Queue
void DestroyQueue(Queue& q) {
    while (q.head)
    {
        Node* old = q.head;
        q.head = old->next;
        free(old);
    }

    q.head = nullptr;
    q.tail = nullptr;
}

// 额外：展示队列
void QueueShow(const Queue& q) {
    Node* node = q.head;
    printf("=== LinkQueue ===\n");
    while (node) {
        printf("%d\n",node->date);
        node = node->next;
    }
    printf("=== LinkQueue ===\n");
}