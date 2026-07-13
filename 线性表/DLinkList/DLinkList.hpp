#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct DNode {
    ElemType data;
    struct DNode* prior;
    struct DNode* next;
} DNode, *DLinkList;

// 初始化双向链表，带头结点
bool InitDLinkList(DLinkList& L);

// 释放链表内存
void FreeDLinkList(DLinkList& L);

// 求表长
uint32_t DLinkListLength(const DLinkList& L);

// 根据位置查找元素
bool DLinkListFindByIndex(const DLinkList& L, uint32_t index, ElemType& elem);

// 插入元素到链表
bool DLinkListInsert(DLinkList& L, uint32_t index, ElemType elem);

// 删除链表中指定位置的元素
bool DLinkListDelete(DLinkList& L, uint32_t index, ElemType& elem);

// 头插
bool DLinkListHeadInsert(DLinkList& L, ElemType elem);

// 头删
bool DLinkListHeadDelete(DLinkList& L, ElemType& elem);

// 展示链表内容
void DLinkListShow(const DLinkList& L);