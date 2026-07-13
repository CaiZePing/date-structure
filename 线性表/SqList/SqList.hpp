#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 50
#define InitSize 10

typedef int ElemType;

// 静态顺序表
typedef struct {
    ElemType data[MAX_SIZE];
    uint32_t length;
} SqList;

// 动态顺序表
typedef struct {
    ElemType* data;
    uint32_t length;
    uint32_t MaxSize;
} SeqList;

// 初始化静态顺序表
void InitList(SqList& L);
// 初始化动态顺序表
void InitList(SeqList& L);

// 显示静态顺序表
void ListShow(SqList& L);
// 显示动态顺序表
void ListShow(SeqList& L);

// 插入元素到静态顺序表
bool ListInsert(SqList& L, uint32_t index, ElemType elem);
// 插入元素到动态顺序表
bool ListInsert(SeqList& L, uint32_t index, ElemType elem);

// 删除元素从静态顺序表
bool ListDelete(SqList& L, uint32_t index, ElemType& elem);
// 删除元素从动态顺序表
bool ListDelete(SeqList& L, uint32_t index, ElemType& elem);

// 按值查找从静态顺序表
int ListFindByValue(SqList& L, ElemType elem);
// 按值查找从动态顺序表
int ListFindByValue(SeqList& L, ElemType elem);

// 释放动态顺序表的内存
void FreeList(SeqList& L);