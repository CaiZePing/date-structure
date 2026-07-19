#include "Stack.hpp"
#include <time.h>



int main() {
    Stack stack;
    InitStack(stack);
    srand((unsigned int)time(NULL));
    // 入栈
    printf("=== 输入 ===\n");
    for (int i = 0; i < 10; ++i) {
        int a = rand()%100;
        printf("%d\n",a);
        Push(stack, a);
    }
    printf("=== 输入 ===\n");

    StackShow(stack);

    // 获取栈顶元素
    int topValue;
    if (GetTop(stack, topValue)) {
        printf("栈顶元素: %d\n", topValue);
    }

    // 出栈
    for (int i = 0; i < 50; ++i) {
        int value;
        if (Pop(stack, value)) {
            printf("出栈元素: %d\n", value);
        }
    }

    // 销毁栈
    DestroyStack(stack);
    return 0;
}