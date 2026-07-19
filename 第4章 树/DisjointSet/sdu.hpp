#include <stdio.h>
#include <stdlib.h>

/**
 * 如果 pa[i] 中的值为负数，表示是根结点，绝对值表示这个树的结点数
 * 为正数，表示这个结点的父节点 索引
 */
typedef struct sdu {
    int* pa;
    size_t size;
    explicit sdu(size_t size_);
    ~sdu();
    // 查找
    size_t find(size_t x);
    // 合并
    void unite(size_t x, size_t y);
    // 展示
    void show();
} sdu;