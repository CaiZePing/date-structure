#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string>

#define MaxVertexNum 100

typedef std::string VertexType;
typedef int InfoType;
/*
对于稀疏矩阵
用数组存储顶点信息
用链表存储每个顶点的边的信息
*/
typedef struct Edge{
    size_t vertex;
    Edge* next;
    InfoType info;   // 权值
} Edge;

typedef struct Vertex{
    size_t index;
    VertexType data;
    Edge* firstEdge;
} VNode, Vertex, AdjList[MaxVertexNum];

typedef struct{
    AdjList vertices;   // 邻接表
    size_t vexnum;      // 顶点数
    size_t edgenum;     // 弧的数量
} ALGraph;

// 初始化
void InitGraph(ALGraph& G);

// 销毁
void DestroyGraph(ALGraph& G);

// 判断图 G 中是否存在 x -> y or y -> x 的边
bool Adjacent(const ALGraph& G, const VNode& x, const VNode& y);

// 列出表 G 中与结点 x 邻接的边
void Neighbors(const ALGraph& G,const Vertex& x);

// 在图中插入顶点 x
bool InsertVertex(ALGraph& G, Vertex x);

// 从图中删除顶点 x
bool RemoveVertex(ALGraph& G, Vertex x);

// 添加边 头插法建边
bool AddEdge(ALGraph& G,const Vertex& x, const Vertex& y, const InfoType weight);

// 删除边
bool RemoveEdge(ALGraph& G, const Vertex& x, const Vertex& y);

// 求顶点的 第一个邻接边，若没有返回 -1
long FirstNeighbor(const ALGraph& G, const Vertex& x);

// 假设图 G 中顶点 y 是顶点 x 的一个邻接点，返回除 y 外顶点 x 的下一个邻接点的顶点号
// 若 y 是 × 的最后一个邻接点，则返回 -1
long NextNeighbor(const ALGraph& G, const Vertex& x, const Vertex& y);

// 获取两个顶点的权值
InfoType GetEdgeValue(const ALGraph& G, const Vertex& x, const Vertex& y);

// 设置两个边的权值
bool SetEdgeValue(ALGraph& G, const Vertex& x, const Vertex& y, const InfoType weight);

// 广搜
void BFSTraverse(const ALGraph& G);

// 最短路径
void BFSMinDistance(const ALGraph& G, const Vertex& x);

// 深搜
void DFSTraverse(const ALGraph& G);

// 将顶点 和对应的边输出
void ShowGraph(const ALGraph& G);

// 计算从 x 为起点到 其它顶点的最短路径
void Dijkstra(const ALGraph& G, const Vertex& x);

// 拓扑排序
bool TopologicalSort(const ALGraph& G);