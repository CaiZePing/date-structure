/**
 * 用于存储 有向图
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MaxVertexNum 100

typedef char VertexType;

typedef struct Edge{
    size_t tailvex;         // 尾弧
    size_t headvex;         // 头弧
    struct Edge* headlink;  // 头弧相同的
    struct Edge* taillink;  // 尾狐相同的
    // InfoType info;       // 弧信息
} Edge;

typedef struct{
    VertexType data;        // 数据
    struct Edge* firstIn;   // 第一个 以 当前 顶点为 弧头 的弧
    struct Edge* firstOut;  // 第一个 以 当前 顶点为 弧尾 的弧
} OrthList[MaxVertexNum];

typedef struct{
    OrthList vertexs;   // 十字链表
    size_t vexnum;      // 顶点数
    size_t edgenum;     // 弧数
} OrthGraph;;
