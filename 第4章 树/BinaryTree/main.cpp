#include "BinaryTree.hpp"
#include <time.h>

int main() {
    BinaryTree T = nullptr;
    srand((unsigned int)time(NULL));
    
    int a[10];
    printf("=== 输入 ===\n");
    for(int i = 0; i < 10; i++) {
        a[i] = rand() % 100;
        printf("%d\n", a[i]);
        addNode(T, a[i]);
    }
    printf("=== 输入 ===\n");
    
    BinaryTreeShow(T, Mode::inorder);
    
    int b = rand() % 10;
    printf("b = %d\n",a[b]);
    removeNode(T, a[b]);
    
    BinaryTreeShow(T, Mode::inorder);
    

    return 0;
}

