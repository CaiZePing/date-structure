#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef int ElemType;

enum class Mode {
    preorder = 0,   // 先序
    inorder,        // 中序
    postorder       // 后序
};

typedef struct Node {
    ElemType data;
    struct Node* left;
    struct Node* right;
} Node, *BinaryTree;


// 添加
bool addNode(BinaryTree& T, ElemType elem);

// 删除
bool removeNode(BinaryTree& T, ElemType elem);

// 遍历
void BinaryTreeShow(const BinaryTree& T, Mode mode);

// 销毁
void DestroyBinaryTree(BinaryTree& T);