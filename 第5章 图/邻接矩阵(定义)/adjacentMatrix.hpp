#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MaxVertexNum 100

typedef char VertexType;
typedef int EdgeType;

typedef struct{
    VertexType vertex[MaxVertexNum];            // 顶点表
    EdgeType edge[MaxVertexNum][MaxVertexNum];  // 邻接矩阵，边表
} MGraph;


