#include "Queue.hpp"

// 初始化
bool InitQueue(Queue& q) {
    q.date = (ElemType*)malloc(INITIAL_CAPACITY * sizeof(ElemType));
    if(!q.date) return false;
    q.capacity = INITIAL_CAPACITY;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
    return true;
}

// 判断是否为空
bool isEmpty(const Queue& q) {
    if(!q.date) return true;
    return q.size == 0;
}

// 入队
bool EnQueue(Queue& q,ElemType elem) {
    if(!q.date) return false;
    if(q.size == q.capacity) {
        // 扩容
        ElemType* newQueue = (ElemType*)realloc(q.date, 2 * q.capacity * sizeof(ElemType));
        if(!newQueue) return false;
        q.date = newQueue;
        q.capacity *= 2;
    }
    q.date[q.tail] = elem;
    q.tail = (++q.tail)%q.capacity;
    q.size++;
    return true;
}

// 出队
bool DeQueue(Queue& q, ElemType& elem) {
    if(!q.date || isEmpty(q)) return false;
    elem = q.date[q.head];
    q.head = (++q.head)%q.capacity;
    q.size--;
    return true;
}

// 首元素
bool GetHead(const Queue& q, ElemType& elem) {
    if(!q.date || isEmpty(q)) return false;
    elem = q.date[q.head];
#if TEST
    printf("elem = %d\n", elem);
#endif
    return true;
}

// 销毁 Queue
void DestroyQueue(Queue& q) {
    if(q.date) free(q.date);
    q.capacity = 0;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
}

// 额外：展示队列
void QueueShow(const Queue& q) {
    if(!q.date) return;
    printf("=== Queue ===\n");
    for(uint32_t i = 0; i < q.size ; i++) {
        printf("%d\n",q.date[(q.head+i)%q.capacity]);
    }
    printf("=== Queue ===\n");
}