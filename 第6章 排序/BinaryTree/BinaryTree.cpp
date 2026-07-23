#include "BinaryTree.hpp"

#define INITIAL_CAPACITY 50

typedef struct Queue {
    Node** data;
    uint32_t capacity;
    uint32_t head, tail;
    uint32_t size; // 这边增加 size 是为了边界检测简单
} Queue;

// 初始化
bool InitQueue(Queue& q) {
    q.data = (Node**)malloc(INITIAL_CAPACITY * sizeof(Node*));
    if(!q.data) return false;
    q.capacity = INITIAL_CAPACITY;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
    return true;
}

// 判断是否为空
bool isEmpty(const Queue& q) {
    if(!q.data) return true;
    return q.size == 0;
}

// 入队
bool EnQueue(Queue& q,Node* elem) {
    if(!q.data) return false;
    if(q.size == q.capacity) {
        // 扩容
        Node** newQueue = (Node**)realloc(q.data, 2 * q.capacity * sizeof(Node*));
        if(!newQueue) return false;
        q.data = newQueue;
        q.capacity *= 2;
    }
    q.data[q.tail] = elem;
    q.tail = (++q.tail)%q.capacity;
    q.size++;
    return true;
}

// 出队
bool DeQueue(Queue& q, Node*& elem) {
    if(!q.data || isEmpty(q)) return false;
    elem = q.data[q.head];
    q.head = (++q.head)%q.capacity;
    q.size--;
    return true;
}

// 首元素
bool GetHead(const Queue& q, Node*& elem) {
    if(!q.data || isEmpty(q)) return false;
    elem = q.data[q.head];
#if TEST
    printf("elem = %d\n", elem);
#endif
    return true;
}

// 销毁 Queue
void DestroyQueue(Queue& q) {
    if(q.data) free(q.data);
    q.capacity = 0;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
}

// 额外：展示队列
void QueueShow(const Queue& q) {
    if(!q.data) return;
    printf("=== Queue ===\n");
    for(uint32_t i = 0; i < q.size ; i++) {
        printf("%p\n",q.data[(q.head+i)%q.capacity]);
    }
    printf("=== Queue ===\n");
}

// 添加
bool addNode(BinaryTree& T, ElemType elem) {
    // 创建新新结点，尽量少出现 elem == data 的情况，放在前面 ok
    // 若是经常出现 elem == data，单独放在需要的地方
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(!newNode) return false;
    newNode->data = elem;
    newNode->left = nullptr;
    newNode->right = nullptr;

    if(T) { // 有根结点
        Node* root = T;
        while(root) {
            if(elem < root->data) { // 左边
                if(root->left)
                    root = root->left;
                else {
                    root->left = newNode;
                    break;
                }
            } else if(elem > root->data){ // 右边
                if(root->right)
                    root = root->right;
                else {
                    root->right = newNode;
                    break;
                }
            } else { // 一样，没有动作
                break;
            }
        }
    } else {
        T = newNode;
    }
    return true;
}

void swap(ElemType& a, ElemType& b){
    ElemType t = a;
    a=b;
    b=t;
}

// 删除
bool removeNode(BinaryTree& T, ElemType elem) {
    if(!T) return false; // 若是没有根结点
    Node* father = nullptr;
    Node* root = T;
    while(root) {
        if(elem == root->data) {
            // 进行删除操作
            while(root) {
                if(!root->left && !root->right) { // 左右都不存在
                    if(root == T) { // 是根结点
                        T = nullptr;
                    } else {
                        if(father->left == root) {
                            father->left = nullptr;
                        } else {
                            father->right = nullptr;
                        }
                    }
                    free(root);
                    break;
                } else if(root->left){ // 左存在
                    Node* left = root->left;
                    while(left->right) {
                        father = left;
                        left = left->right;
                    }
                    swap(left->data, root->data);
                    root = left;
                } else { // 右存在
                    Node* right = root->right;
                    while(right->left) {
                        father = right;
                        right = right->left;
                    }
                    swap(right->data, root->data);
                    root = right;
                }
            }
            return true;
        } else if(elem < root->data) {
            father = root;
            root = root->left;
        } else {
            father = root;
            root = root->right;
        }
    }
    return false;
}

void preorder(const Node* node) {
    // printf("preorder\n");
    printf("%d\n",node->data);
    if(node->left) preorder(node->left);
    if(node->right) preorder(node->right);
}
void inorder(const Node* node) {
    // printf("inorder\n");
    if(node->left) inorder(node->left);
    printf("%d\n",node->data);
    if(node->right) inorder(node->right);
}
void postorder(const Node* node) {
    // printf("postorder\n");
    if(node->left) postorder(node->left);
    if(node->right) postorder(node->right);
    printf("%d\n",node->data);
}

// 遍历
void BinaryTreeShow(const BinaryTree& T, Mode mode) {
    if(!T) return;
    printf("=== 二叉树 ===\n");
    switch(mode) {
        case Mode::preorder: preorder(T); break;
        case Mode::inorder: inorder(T); break;
        case Mode::postorder: postorder(T); break;
    }
    printf("=== 二叉树 ===\n");
}

// 销毁
void DestroyBinaryTree(BinaryTree& T) {
    if(!T) return;
    Queue q;
    InitQueue(q);
    EnQueue(q, T);
    Node* node;
    while(!isEmpty(q)) { // 队列不为空
        DeQueue(q, node);
        if(node->left) EnQueue(q, node->left);
        if(node->right) EnQueue(q, node->right);
        free(node);
    }
}