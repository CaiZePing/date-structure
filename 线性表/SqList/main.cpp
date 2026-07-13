#include "SqList.hpp"

int main() {
    SqList staticList;
    SeqList dynamicList;

    // 初始化静态顺序表
    InitList(staticList);
    // 初始化动态顺序表
    InitList(dynamicList);

    // 插入元素到静态顺序表
    ListInsert(staticList, 0, 10);
    ListInsert(staticList, 1, 20);
    ListInsert(staticList, 2, 30);

    // 插入元素到动态顺序表
    ListInsert(dynamicList, 0, 100);
    ListInsert(dynamicList, 1, 200);
    ListInsert(dynamicList, 2, 300);

    // 显示顺序表内容
    ListShow(staticList);
    ListShow(dynamicList);

    // 删除元素从静态顺序表
    ElemType deletedElem;
    ListDelete(staticList, 2, deletedElem); // 删除第二个元素
    printf("Deleted element from static list: %d\n", deletedElem);
    // 删除元素从动态顺序表
    ListDelete(dynamicList, 1, deletedElem); // 删除第一个元素
    printf("Deleted element from dynamic list: %d\n", deletedElem);

    // 显示顺序表内容
    ListShow(staticList);
    ListShow(dynamicList);

    if (!ListInsert(staticList, 2, 25)) {
        printf("Failed to insert 25 into static list\n");
    }
    if (!ListInsert(dynamicList, 2, 250)) {
        printf("Failed to insert 250 into dynamic list\n");
    }

    // 显示顺序表内容
    ListShow(staticList);
    ListShow(dynamicList);   

    // 释放动态顺序表的内存
    FreeList(dynamicList);

    return 0;
}
