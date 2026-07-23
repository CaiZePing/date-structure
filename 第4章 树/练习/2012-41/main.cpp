#include <stdio.h>
#include <stdlib.h>

void hebing(int*& s,int a[],size_t asize,int b[],size_t bsize) {
    size_t i=0,j=0;
    if(s) free(s);
    s = (int*)malloc((asize + bsize) * sizeof(int));
    while(i < asize && j < bsize) {
        if(a[i] < b[j]) {
            s[i + j] = a[i++];
        } else {
            s[i + j] = b[j++];
        }
    }
    // 哪个没有结束的再复制到 s 中
}
