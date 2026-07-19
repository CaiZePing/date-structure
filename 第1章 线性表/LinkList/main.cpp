#include "LinkList.hpp"

int main() {
    LinkList myList;

    // 初始化链表
    if (!InitLinkList(myList)) {
        printf("Failed to initialize linked list.\n");
        return 1;
    }

    // 插入元素到链表
    LinkListInsert(myList, 1, 10);
    LinkListInsert(myList, 2, 20);
    LinkListInsert(myList, 3, 30);

    // 显示链表长度
    printf("Length of linked list: %u\n", LinkListLength(myList));
    // 显示链表内容
    LinkListShow(myList);

    // 查找元素
    ElemType elem;
    if (LinkListFindByIndex(myList, 2, elem)) {
        printf("Element at index 2: %d\n", elem);
    } else {
        printf("Element not found at index 2.\n");
    }

    // 删除元素
    if (LinkListDelete(myList, 2, elem)) {
        printf("Deleted element: %d\n", elem);
    } else {
        printf("Failed to delete element at index 2.\n");
    }

    // 显示链表长度 after deletion
    printf("Length of linked list after deletion: %u\n", LinkListLength(myList));

    // 显示链表内容 after deletion
    LinkListShow(myList);
    
    // 释放链表内存
    FreeLinkList(myList);

    return 0;
}