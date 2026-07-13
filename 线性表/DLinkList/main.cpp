#include "DLinkList.hpp"

int main() {
    DLinkList myDList;

    printf("Doubly Linked List Operations:\n");

    // 初始化双向链表
    if (!InitDLinkList(myDList)) {
        printf("Failed to initialize doubly linked list.\n");
        return 1;
    }

    // 插入元素到双向链表
    DLinkListInsert(myDList, 1, 10);
    DLinkListInsert(myDList, 2, 20);
    DLinkListInsert(myDList, 3, 30);

    // 显示双向链表长度
    printf("Length of doubly linked list: %u\n", DLinkListLength(myDList));
    // 显示双向链表内容
    DLinkListShow(myDList);

    // 查找元素
    ElemType elem;
    if (DLinkListFindByIndex(myDList, 2, elem)) {
        printf("Element at index 2: %d\n", elem);
    } else {
        printf("Element not found at index 2.\n");
    }

    // 删除元素
    if (DLinkListDelete(myDList, 2, elem)) {
        printf("Deleted element: %d\n", elem);
    } else {
        printf("Failed to delete element at index 2.\n");
    }

    // 显示双向链表长度 after deletion
    printf("Length of doubly linked list after deletion: %u\n", DLinkListLength(myDList));

    // 显示双向链表内容 after deletion
    DLinkListShow(myDList);
    
    // 释放双向链表内存
    FreeDLinkList(myDList);

    return 0;
}