#include "Queue.hpp"
#include <time.h>

int main() {
    Queue q;
    InitQueue(q);
    srand((unsigned int)time(NULL));

    // 添加队列
    printf("=== 增加 ===\n");
    for(int i = 0; i < 10; i++) {
        int a = rand()%100;
        printf("%d\n",a);
        EnQueue(q, a);
    }
    printf("=== 增加 ===\n");

    QueueShow(q);

    int a;
#if TEST
    printf("%u %u %u\n",q.head, q.tail, q.size);
#endif
    if(GetHead(q, a)) printf("队首元素：%d\n", a);
    else printf("没有队首元素\n");
    if(DeQueue(q, a)) printf("出队元素：%d\n", a);
    else printf("没有出队元素\n");
    if(DeQueue(q, a)) printf("出队元素：%d\n", a);
    else printf("没有出队元素\n");
    if(DeQueue(q, a)) printf("出队元素：%d\n", a);
    else printf("没有出队元素\n");
    
    QueueShow(q);


    DestroyQueue(q);
    return 0;
}