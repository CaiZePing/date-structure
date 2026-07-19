#include <stdlib.h>
#include <stdbool.h>

template<class T>
class Stack{
public:
    Stack();
    Stack(uint32_t capacity);
    ~Stack();

    // 是否为空
    bool IsEmpty();

    // 入栈
    bool Push(T value);

    // 出栈
    bool Pop(T& value);

    // 获取栈顶元素
    bool GetTop(T& value);

    // 展示
    void Show();
private:
    T* data;
    uint32_t capacity;    // 当前的容量
    int top;         // 栈顶元素的索引
};

