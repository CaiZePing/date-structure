#include "DLinkList.hpp"

// 初始化双向链表，带头结点
bool InitDLinkList(DLinkList& L) {
    L = (DNode*)malloc(sizeof(DNode));
    if (!L) {
        return false; // 内存分配失败
    }
    L->prior = nullptr;
    L->next = nullptr;
    return true;
}

// 释放链表内存
void FreeDLinkList(DLinkList& L) {
    DNode* current = L;
    while (current) {
        DNode* nextNode = current->next;
        free(current);
        current = nextNode;
    }
    L = nullptr; // 将链表指针置为空
}

// 求表长
uint32_t DLinkListLength(const DLinkList& L) {
    uint32_t length = 0;
    DNode* current = L->next; // 跳过头结点
    while (current) {
        length++;
        current = current->next;
    }
    return length;
}

// 根据位置查找元素
bool DLinkListFindByIndex(const DLinkList& L, uint32_t index, ElemType& elem) {
    if (index < 1 || index > DLinkListLength(L)) {
        return false; // 索引越界
    }
    DNode* current = L->next; // 跳过头结点
    for (uint32_t i = 1; i < index; i++) {
        current = current->next;
    }
    elem = current->data;
    return true;
}

// 插入元素到链表
bool DLinkListInsert(DLinkList& L, uint32_t index, ElemType elem) {
    if (index < 1 || index > DLinkListLength(L) + 1) {
        return false; // 索引越界
    }
    DNode* current = L;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    if (!newNode) {
        return false; // 内存分配失败
    }
    newNode->data = elem;
    newNode->next = current->next;
    newNode->prior = current;
    if (current->next) {
        current->next->prior = newNode;
    }
    current->next = newNode;
    return true;
}

// 删除链表中指定位置的元素
bool DLinkListDelete(DLinkList& L, uint32_t index, ElemType& elem) {
    if (index < 1 || index > DLinkListLength(L)) {
        return false; // 索引越界
    }
    DNode* current = L->next; // 跳过头结点
    for (uint32_t i = 1; i < index; i++) {
        current = current->next;
    }
    elem = current->data;
    current->prior->next = current->next;
    if (current->next) {
        current->next->prior = current->prior;
    }
    free(current);
    return true;
}

// 头插
bool DLinkListHeadInsert(DLinkList& L, ElemType elem) {
    return DLinkListInsert(L, 1, elem);
}

// 头删
bool DLinkListHeadDelete(DLinkList& L, ElemType& elem) {
    return DLinkListDelete(L, 1, elem);
}

// 展示链表内容
void DLinkListShow(const DLinkList& L) {
    DNode* current = L->next; // 跳过头结点
    printf("Doubly Linked List: ");
    while (current) {
        printf("%d <-> ", current->data);
        current = current->next;
    }
    printf("nullptr\n");
}