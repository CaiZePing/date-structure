#include <stdio.h>
#include <time.h>

#include "operation.hpp"


int main() {
    srand((unsigned int)time(NULL));

    Stack<int> stackInt;
    for (int i = 0; i < 10; i++) {
        int a = rand();
        printf("%d\n", a);
        stackInt.Push(a);
    }

    printf("=== ===\n");

    stackInt.Show();

    return 0;
}