#include "sdu.hpp"

sdu::sdu(size_t size_)
    : size(size_) {
    pa = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) pa[i] = -1;
}

sdu::~sdu() {
    free(pa);
}


// 查找
size_t sdu::find(size_t x) {
    // 在查找的同时，采用路径压缩
    return pa[x] < 0 ? x : pa[x] = find(pa[x]);
}

// 合并
void sdu::unite(size_t x, size_t y) {
    size_t rootx = find(x);
    size_t rooty = find(y);
    // 谁小 谁结点数 多
    if(pa[rootx] < pa[rooty]) {
        pa[rootx] += pa[rooty];
        pa[rooty] = rootx;
    } else {
        pa[rooty] += pa[rootx];
        pa[rootx] = rooty;
    }
}

// 展示
void sdu::show() {
    for(int i = 0; i < size; i++) {
        printf("%d ", pa[i]);
    }
    putchar('\n');
}