/**
 * 这个主要用于存储 无向图
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MaxVertexNum 100

typedef char VertexType;

/*
若将顶点数组数着放
顶点 i 链表是 行
顶点 j 链表是 列
*/
typedef struct Edge{
    size_t vexi;        // 一个顶点
    size_t vexk;        // 另一个
    struct Edge* linki; // 顶点 i 链表
    struct Edge* linkj; // 顶点 j 链表
    // InfoType info;   // 弧信息
} Edge;

typedef struct{
    VertexType data;        // 数据
    struct Edge* firstEdge; // 第一个 边
} AdjMultilist[MaxVertexNum];

typedef struct{
    AdjMultilist vertexs;   // 邻接多重表
    size_t vexnum;          // 顶点数
    size_t edgenum;         // 弧数
} AMGraph;;
