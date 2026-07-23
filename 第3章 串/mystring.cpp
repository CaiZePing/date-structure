#include "mystring.hpp"

// 赋值操作
bool StrAssign(MyStr& s,char* chars) {
    size_t size = 0;
    // 计算 chars 的长度
    while(chars[size++] != '\0');
#if TEST
    printf("size = %zu\n",size);
#endif
    // 申请空间
    s.data = (char*)malloc(size * sizeof(char));
    // 判断是否申请成功
    if(!s.data) return false;
    // 将 chars 的值 复制 到 s.data 中
    for (size_t i = 0; i < size; i++) s.data[i] = chars[i];
    // s 的大小
    s.size = size;
    return true;
}

// 复制
bool StrCopy(MyStr& s,const MyStr& a) {
    if(a.size < s.size) {
        char* newptr = (char*)realloc(s.data, a.size);
        if(!newptr) return false;
        s.data = newptr;
    } else if(a.size > s.size){
        if(s.data) free(s.data);
        s.data = (char*)malloc(a.size * sizeof(char));
        if(!s.data) return false;
    }
    for(size_t i = 0; i < a.size; i++) s.data[i] = a.data[i];
    s.size = a.size;
    return true;
}

// 判空
bool StrEmpty(const MyStr& s) {
    return s.size == 0;
}

// 比较操作
int StrCompare(const MyStr& s,const MyStr& a) {
    return 0;
}

// 求串长
size_t StrLength(const MyStr& s) {
#ifdef NoClear
    // 这边有清空这个操作，如果没有清空这个操作这个就可以完成
    return s.size ? s.size - 1 : 0;
#else
    if(!s.size) return 0;
    size_t size = 0;
    while(s.data[size] != '\0') size++;
    return size;
#endif
}

// 求子串
bool SubString(MyStr& sub, const MyStr& s, size_t pos,size_t len) {
    // pos + len - 1 great s.size
    if(pos + len - 1 > s.size) return false;
    // 为了处理截取 s 到 '\0',不这样做的话，会多开辟一个空间，纯不舒服
    bool isend = (pos + len) != s.size;
    // 将 sub 的大小变更一下
    if(len < sub.size) {
        // 因为需要在截取的最后加上 '\0'
        char* newptr = (char*)realloc(sub.data, len + isend);
        if(!newptr) return false;
        sub.data = newptr;
    } else if(len > sub.size) {
        if(sub.data) free(sub.data);
        sub.data = (char*)malloc((len + isend) * sizeof(char));
        if(!sub.data) return false;
    }
    // 将截取 的 复制 到 sub
    for (size_t i = 0; i < len; i++) sub.data[i] = s.data[pos + i];
    if(!isend) sub.data[len] = '\0';
    sub.size = len + isend;
    return true;
}

// 串连接
bool Concat(MyStr& s,const MyStr& a,const MyStr& b) {
    if(a.size + b.size - 1 < s.size) {
        char* newptr = (char*)realloc(s.data, a.size + b.size - 1);
        if(!newptr) return false;
        s.data = newptr;
    } else if(a.size + b.size - 1 > s.size){
        if(s.data) free(s.data);
        s.data = (char*)malloc((a.size + b.size - 1) * sizeof(char));
        if(!s.data) return false;
    }

    for(size_t i = 0; i < a.size - 1; i++) s.data[i] = a.data[i];
    for(size_t i = 0; i < b.size; i++) s.data[a.size + i - 1] = b.data[i];

    s.size = a.size + b.size - 1;
    return true;
}

// 定位操作，查找子串在主串中的位置
int Index(const MyStr& s,const MyStr& a) {
    // 采用 kmp 算法
#if NEXT
    uint32_t* next = (uint32_t*)malloc((a.size - 1) * sizeof(uint32_t));
    next[0] = 0;
    // 计算 next
    size_t len = 0; // 当前最长公共前后缀长度
    uint32_t i = 1, j;
    while ( i < a.size - 1) {
        // 如果当前两个一样
        if(a.data[len] == a.data[i]) {
            // 公共前后缀长度 + 1，将值赋给 next 数组
            next[i++] = (++len);
        } else if(len == 0) { // 当前没有公共前后缀长度
            next[i++] = 0; // 直接将 next 值设为 0
        } else { // len 有值，将 next[len - 1] 值 给 len，说明之前的值是一样的
            len = next[len - 1];
        }
    }
#if TEST
    printf("== next ==\n");
    for(i = 0; i < a.size - 1; i++) {
        printf("%u ",next[i]);
    }
    printf("\n== next ==\n");
#endif
    i = 0;
    j = 0;
    while ( i < s.size - 1) {
        if(s.data[i] == a.data[j]) {
            i++;
            j++;
        } else if(j > 0) {
            j = next[j - 1];
        } else {
            i++;
        }
        if(j == a.size - 1) {
            free(next);
            return i - j;
        }
    }
    free(next);
#else
    /**
     * 1. 第 0 位 为 0
     * 2. 第 1 位 若与 第 0 位 相同 = 0 
     * 3. 从第 2 位 开始和 data[next[j]] 的值进行比较
     *   1. 相同 = next[next[j]] 别人的值
     *   2. 不同 = next[j] 自己的值
     */
    uint32_t* nextval = (uint32_t*)malloc((a.size - 1) * sizeof(uint32_t));
    nextval[0] = 0;
    uint32_t i = 1, j = 0;
    while(i < a.size - 1) {
        if(j == 0 || a.data[i] == a.data[j]) {
            i++; j++;
            if(a.data[i] != a.data[j]) nextval[i] = j;
            else nextval[i] = nextval[j];
        } else {
            j = nextval[j];
        }
    }
#if TEST
    printf("== nextval ==\n");
    for(i = 0; i < a.size - 1; i++) {
        printf("%u ",nextval[i]);
    }
    printf("\n== nextval ==\n");
#endif
    i = 0;
    j = 0;
    while ( i < s.size - 1) {
        if(s.data[i] == a.data[j]) {
            i++;
            j++;
        } else if(j > 0) {
            j = nextval[j - 1];
        } else {
            i++;
        }
        if(j == a.size - 1) {
            free(nextval);
            return i - j;
        }
    }
    free(nextval);
#endif
    return -1;
}

// 查找一个 字符所在的位置
int FindChar(const MyStr& s,char c) {
    for(int i = 0; i < s.size; i++) {
        if(c == s.data[i]) return i;
    }
    return -1;
}

#ifndef NoClear
// 清空
void ClearString(MyStr& s) {
    if(s.data) s.data[0] = '\0';
}
#endif

// 销毁
void DestroyString(MyStr& s) {
    if(s.data) free(s.data);
    s.size = 0;
}

// 展示
void StringShow(const MyStr& s) {
    printf("%s\n", s.data);
}