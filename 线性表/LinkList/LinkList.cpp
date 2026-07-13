#include "LinkList.hpp"

// 初始化链表，带头结点
bool InitLinkList(LinkList& L) {
    // 因为 LinkList 是一个指针类型，所以我们需要使用 malloc 来分配内存
    L = (LinkList)malloc(sizeof(LNode));
    if (!L) return false;
    L->next = nullptr;
    return true;
}

// 释放链表内存
void FreeLinkList(LinkList& L) {
    LNode* current = L;
    while (current) {
        LNode* nextNode = current->next;
        free(current);
        current = nextNode;
    }
    L = nullptr; // 将指针置为 nullptr，避免悬空指针
}

// 求表长
uint32_t LinkListLength(const LinkList& L) {
    uint32_t length = 0;
    LNode* current = L->next; // 跳过头结点
    while (current) {
        length++;
        current = current->next;
    }
    return length;
}

// 根据位置查找元素
bool LinkListFindByIndex(const LinkList& L, uint32_t index, ElemType& elem) {
    if (index == 0) return false; // 链表索引从 1 开始
    LNode* current = L->next; // 跳过头结点
    uint32_t currentIndex = 1;
    while (current && currentIndex < index) {
        current = current->next;
        currentIndex++;
    }
    if (!current) return false; // 超出链表长度
    elem = current->date;
    return true;
}

// 插入元素到链表
/**
 * 这里使用后插入法，即在指定位置的前一个节点之后插入新节点
 * 如果要实现前插，可以使用后插的方式完成，找到插入节点的前驱节点，然后将新节点插入到前驱节点之后即可
 * 可以使用巧妙的方法来实现前插法，即在指定位置的节点之后插入新节点，然后交换数据域的值，这样就实现了前插的效果
 */
bool LinkListInsert(LinkList& L, uint32_t index, ElemType elem) {
    if (index == 0) return false; // 链表索引从 1 开始
    LNode* current = L; // 从头结点开始
    uint32_t currentIndex = 0;
    while (current && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }
    if (!current) return false; // 超出链表长度

    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    if (!newNode) return false; // 内存分配失败
    newNode->date = elem;
    newNode->next = current->next;
    current->next = newNode;
    return true;
}

// 删除链表中指定位置的元素
bool LinkListDelete(LinkList& L, uint32_t index, ElemType& elem) {
    if (index == 0) return false; // 链表索引从 1 开始
    LNode* current = L; // 从头结点开始
    uint32_t currentIndex = 0;
    while (current && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }
    if (!current || !current->next) return false; // 超出链表长度

    LNode* nodeToDelete = current->next;
    elem = nodeToDelete->date;
    current->next = nodeToDelete->next;
    free(nodeToDelete);
    return true;
}

// 头插
bool LinkListHeadInsert(LinkList& L, ElemType elem) {
    LNode* newNode = (LNode*)malloc(sizeof(LNode));
    if (!newNode) return false; // 内存分配失败
    newNode->date = elem;
    newNode->next = L->next;
    L->next = newNode;
    return true;
}

// 头删
bool LinkListHeadDelete(LinkList& L, ElemType& elem) {
    if (!L->next) return false; // 链表为空，无法删除
    LNode* nodeToDelete = L->next;
    elem = nodeToDelete->date;
    L->next = nodeToDelete->next;
    free(nodeToDelete);
    return true;
}

// 展示链表内容
void LinkListShow(const LinkList& L) {
    LNode* current = L->next; // 跳过头结点
    printf("Linked List: ");
    while (current) {
        printf("%d -> ", current->date);
        current = current->next;
    }
    printf("nullptr\n");
}