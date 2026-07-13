#include "SqList.hpp"

// 初始化静态顺序表
void InitList(SqList& L) {
    L.length = 0;
}
// 初始化动态顺序表
void InitList(SeqList& L) {
    L.data = (ElemType*)malloc(InitSize * sizeof(ElemType));
    L.length = 0;
    L.MaxSize = InitSize;
}

// 显示静态顺序表
void ListShow(SqList& L) {
    printf("Static List: ");
    for (uint32_t i = 0; i < L.length; ++i) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}
// 显示动态顺序表
void ListShow(SeqList& L) {
    printf("Dynamic List: ");
    for (uint32_t i = 0; i < L.length; ++i) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}

// 插入元素到静态顺序表
bool ListInsert(SqList& L, uint32_t index, ElemType elem) {
    if(index < 0 || index > L.length || L.length >= MAX_SIZE) {
        return false; // 插入位置不合法或表满
    }
    for (uint32_t i = L.length; i > index; --i) {
        L.data[i] = L.data[i - 1]; // 元素后移
    }
    L.data[index] = elem; // 在指定位置插入元素
    L.length++;
    return true;
}
// 插入元素到动态顺序表
bool ListInsert(SeqList& L, uint32_t index, ElemType elem) {
    if(index < 0 || index > L.length) {
        return false; // 插入位置不合法
    }
    if(L.length >= L.MaxSize) {
        // 表满，需要扩容
        // 因为 realloc 可能会返回NULL，所以我们需要一个临时指针来接收返回值
        // realloc 失败时，原来的内存不会被释放，所以我们不会丢失数据
        // 原地扩容，没事
        // 分配新内存，realloc 都会将原来的数据复制到新内存中
        ElemType* new_ptr = (ElemType*)realloc(L.data, (2*L.MaxSize) * sizeof(ElemType));
        if(!new_ptr) {
            return false; // 内存分配失败
        }
        L.data = new_ptr;
        L.MaxSize *= 2;
    }
    for (uint32_t i = L.length; i > index; --i) {
        L.data[i] = L.data[i - 1]; // 元素后移
    }
    L.data[index] = elem; // 在指定位置插入元素
    L.length++;
    return true;
}

// 删除元素从静态顺序表
bool ListDelete(SqList& L, uint32_t index, ElemType& elem) {
    if(index < 0 || index > L.length - 1) {
        return false; // 删除位置不合法
    }
    elem = L.data[index]; // 保存被删除的元素
    for (uint32_t i = index + 1; i < L.length; ++i) {
        L.data[i - 1] = L.data[i]; // 元素前移
    }
    L.length--;
    return true;
}
// 删除元素从动态顺序表
bool ListDelete(SeqList& L, uint32_t index, ElemType& elem) {
    if(index < 0 || index > L.length - 1) {
        return false; // 删除位置不合法
    }
    elem = L.data[index]; // 保存被删除的元素
    for (uint32_t i = index + 1; i < L.length; ++i) {
        L.data[i - 1] = L.data[i]; // 元素前移
    }
    L.length--;
    // 检查是否需要缩小容量
    if (L.length < L.MaxSize / 4 && L.MaxSize > InitSize) {
        // 如果当前长度小于最大容量的四分之一，并且最大容量大于初始容量，则缩小容量
        ElemType* new_ptr = (ElemType*)realloc(L.data, (L.MaxSize / 2) * sizeof(ElemType));
        if(new_ptr) {
            L.data = new_ptr;
            L.MaxSize /= 2;
        }
    }
    return true;
}

// 按值查找从静态顺序表
int ListFindByValue(SqList& L, ElemType elem) {
    for (uint32_t i = 0; i < L.length; ++i) {
        if (L.data[i] == elem) {
            return i; // 返回索引，位置从0开始
        }
    }
    return -1; // 未找到
}
// 按值查找从动态顺序表
int ListFindByValue(SeqList& L, ElemType elem) {
    for (uint32_t i = 0; i < L.length; ++i) {
        if (L.data[i] == elem) {
            return i; // 返回索引，位置从0开始
        }
    }
    return -1; // 未找到
}

// 释放动态顺序表的内存
void FreeList(SeqList& L) {
    free(L.data);
    L.data = nullptr;
    L.length = 0;
    L.MaxSize = 0;
}