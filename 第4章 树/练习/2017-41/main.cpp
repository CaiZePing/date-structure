#include <stdio.h>
#include <stdlib.h>
#include <stack>
#include <unordered_map>

typedef struct node{
    char data[10];
    struct node *left, *right;
} *Btree;

// 转换为中缀
void zhuanhuan(Btree& T,char*& str) {
    std::stack<struct node*> stack;
    std::unordered_map<struct node*, int> hash;
    node* root;
    stack.push(T);
    hash[T] = 0;
    while(!stack.empty()){
        root = stack.top();
        // 如果存在
        auto it = hash.find(root);
        if(it == hash.end()){ // 不在 hash 里面
            if(root->left) { // 将左边放入
                stack.push(root->left);
                hash[root->left] = 0;
            } else {
                printf("%s",root->data);
            }
        }
    }
}