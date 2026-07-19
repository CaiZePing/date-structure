#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct MyStr{
    char* data = nullptr;
    size_t size = 0;        // data 的大小，不是串长，串长度取决于 '\0' 在哪
} MyStr;

// 赋值操作
bool StrAssign(MyStr& s,char* chars);

// 复制
bool StrCopy(MyStr& s,const MyStr& a);

// 判空
bool StrEmpty(const MyStr& s);

// 比较操作
int StrCompare(const MyStr& s,const MyStr& a);

// 求串长
size_t StrLength(const MyStr& s);

// 求子串
bool SubString(MyStr& sub, const MyStr& s, size_t pos,size_t len);

// 串连接
bool Concat(MyStr& s,const MyStr& a,const MyStr& b);

// 定位操作，查找子串在主串中的位置
int Index(const MyStr& s,const MyStr& a);

// 查找一个 字符所在的位置
int FindChar(const MyStr& s,char c);

#ifndef NoClear
// 清空
void ClearString(MyStr& s);
#endif

// 销毁
void DestroyString(MyStr& s);

// 展示
void StringShow(const MyStr& s);