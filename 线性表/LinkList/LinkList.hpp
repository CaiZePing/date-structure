#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef int ElemType;


typedef struct LNode{
    ElemType date;
    struct LNode* next;
} LNode, *LinkList;

// 初始化链表，带头结点
bool InitLinkList(LinkList& L);

// 释放链表内存
void FreeLinkList(LinkList& L);

// 求表长
uint32_t LinkListLength(const LinkList& L);

// 根据位置查找元素
bool LinkListFindByIndex(const LinkList& L, uint32_t index, ElemType& elem);

// 插入元素到链表
bool LinkListInsert(LinkList& L, uint32_t index, ElemType elem);

// 删除链表中指定位置的元素
bool LinkListDelete(LinkList& L, uint32_t index, ElemType& elem);

// 头插
bool LinkListHeadInsert(LinkList& L, ElemType elem);

// 头删
bool LinkListHeadDelete(LinkList& L, ElemType& elem);

// 展示链表内容
void LinkListShow(const LinkList& L);