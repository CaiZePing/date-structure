#include "adjacencyList.hpp"
#include <stdint.h>

#if 1
/**
 * 队列
 * 用于广搜和深搜
 */
#define INITIAL_CAPACITY 50

typedef size_t ElemType;

typedef struct Queue {
    ElemType* date;
    uint32_t capacity;
    uint32_t head, tail;
    uint32_t size; // 这边增加 size 是为了边界检测简单
} Queue;

// 初始化
bool InitQueue(Queue& q) {
    if(q.date) free(q.date);
    q.date = (ElemType*)malloc(INITIAL_CAPACITY * sizeof(ElemType));
    if(!q.date) return false;
    q.capacity = INITIAL_CAPACITY;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
    return true;
}

// 判断是否为空
bool isEmpty(const Queue& q) {
    if(!q.date) return true;
    return q.size == 0;
}

// 入队
bool EnQueue(Queue& q,ElemType elem) {
    if(!q.date) return false;
    if(q.size == q.capacity) {
        // 扩容
        ElemType* newQueue = (ElemType*)realloc(q.date, 2 * q.capacity * sizeof(ElemType));
        if(!newQueue) return false;
        q.date = newQueue;
        q.capacity *= 2;
    }
    q.date[q.tail] = elem;
    q.tail = (++q.tail)%q.capacity;
    q.size++;
    return true;
}

// 出队
bool DeQueue(Queue& q, ElemType& elem) {
    if(!q.date || isEmpty(q)) return false;
    elem = q.date[q.head];
    q.head = (++q.head)%q.capacity;
    q.size--;
    return true;
}

// 首元素
bool GetHead(const Queue& q, ElemType& elem) {
    if(!q.date || isEmpty(q)) return false;
    elem = q.date[q.head];
#if TEST
    printf("elem = %zu\n", elem);
#endif
    return true;
}

// 销毁 Queue
void DestroyQueue(Queue& q) {
    if(q.date) free(q.date);
    q.capacity = 0;
    q.head = 0;
    q.tail = 0;
    q.size = 0;
}

// 额外：展示队列
void QueueShow(const Queue& q) {
    if(!q.date) return;
    printf("=== Queue ===\n");
    for(uint32_t i = 0; i < q.size ; i++) {
        printf("%zu\n",q.date[(q.head+i)%q.capacity]);
    }
    printf("=== Queue ===\n");
}
#endif

// 初始化
void InitGraph(ALGraph& G) {
    G.vexnum = 0;
    G.edgenum = 0;
    for (size_t i = 0; i < MaxVertexNum; ++i) {
        G.vertices[i].index = i;
        G.vertices[i].data = "";
        G.vertices[i].firstEdge = NULL;
    }
}

// 销毁
void DestroyGraph(ALGraph& G) {
    for (size_t i = 0; i < G.vexnum; ++i) {
        Edge* edge = G.vertices[i].firstEdge;
        while (edge) {
            Edge* next = edge->next;
            free(edge);
            edge = next;
        }
        G.vertices[i].firstEdge = NULL;
    }
    G.vexnum = 0;
    G.edgenum = 0;
}

// 判断图 G 中是否存在 x -> y or y -> x 的边
bool Adjacent(const ALGraph& G, const VNode& x, const VNode& y) {
    Edge* edge = x.firstEdge;
    while(edge) {
        if(edge->vertex == y.index)
            return true;
        else
            edge = edge->next;
    }
    return false;
}

// 列出表 G 中与结点 x 邻接的边
void Neighbors(const ALGraph& G,const Vertex& x);

// 在图中插入顶点 x
bool InsertVertex(ALGraph& G, Vertex x);

// 从图中删除顶点 x
bool RemoveVertex(ALGraph& G, Vertex x);

// 添加边 头插法建边
bool AddEdge(ALGraph& G,const Vertex& x, const Vertex& y, const InfoType weight) {
    Edge* edge = (Edge*)malloc(sizeof(Edge));
    if(!edge) return false;
    edge->vertex = y.index;
    edge->info = weight;
    edge->next = G.vertices[x.index].firstEdge;
    G.vertices[x.index].firstEdge = edge;
    G.edgenum++;
    return true;
}

// 删除边
bool RemoveEdge(ALGraph& G, const Vertex& x, const Vertex& y);

// 求顶点的 第一个邻接边，若没有返回 -1
long FirstNeighbor(const ALGraph& G, const Vertex& x) {
    return x.firstEdge ? x.firstEdge->vertex : -1;
}

// 假设图 G 中顶点 y 是顶点 x 的一个邻接点，返回除 y 外顶点 x 的下一个邻接点的顶点号
// 若 y 是 × 的最后一个邻接点，则返回 -1
long NextNeighbor(const ALGraph& G, const Vertex& x, const Vertex& y) {
    for(auto p = x.firstEdge; p ; p = p->next) {
        if(p->vertex == y.index) {
            return p->next ? p->vertex : -1;
        }
    }
    return -1;
}

// 获取两个顶点的权值，假设一定有 x -> y 的边
InfoType GetEdgeValue(const ALGraph& G, const Vertex& x, const Vertex& y) {
    for(auto p = x.firstEdge; p ; p = p->next) {
        if(p->vertex == y.index)
            return p->info;
    }
    return -1;
}

// 设置两个边的权值
bool SetEdgeValue(ALGraph& G, const Vertex& x, const Vertex& y, const InfoType weight) {
    for(auto p = x.firstEdge; p ; p = p->next) {
        if(p->vertex == y.index) {
            p->info = weight;
            return true;
        }
    }
    return AddEdge(G, x, y, weight);
}

// 用于广搜 和 深搜
static bool visited[MaxVertexNum];
static Queue Q;

static void visit(const ALGraph& G, size_t i) {
    printf("%s\n", G.vertices[i].data.c_str());
}

// 广搜
static void BFS(const ALGraph& G, size_t i) {
    visit(G, i);
    visited[i] = true;
    EnQueue(Q, i);
    while(!isEmpty(Q)) {
        size_t u;
        DeQueue(Q, u);
        for(auto p = G.vertices[u].firstEdge; p ; p = p->next) {
            size_t v = p->vertex;
            if(visited[v] == false) {
                visit(G, v);
                visited[v] = true;
                EnQueue(Q, v);
            }
        }
    }
}

// 广搜
void BFSTraverse(const ALGraph& G) {
    for(int i = 0; i < MaxVertexNum; i++)
        visited[i] = false;
    // 初始化 队列
    InitQueue(Q);
    for (int i = 0; i < G.vexnum; i++)
        if(!visited[i])
            BFS(G, i);
    DestroyQueue(Q);
}

// 最短路径
void BFSMinDistance(const ALGraph& G, const Vertex& x) {
    size_t d[MaxVertexNum];
    for(size_t i = 0; i < MaxVertexNum; i++) {
        d[i] = SIZE_T_MAX;
        visited[i] = false;
    }
    visited[x.index] = true;
}

// 深搜
void DFS(const ALGraph& G, size_t i) {
    visit(G, i);
    visited[i] = true;
    for(auto p = G.vertices[i].firstEdge; p ; p = p->next) {
        auto j = p->vertex;
        if(visited[j] == false)
            DFS(G, j);
    }
}

// 深搜
void DFSTraverse(const ALGraph& G) {
    for(int i = 0; i < MaxVertexNum; i++)
        visited[i] = false;
    for (int i = 0; i < G.vexnum; i++)
        if(!visited[i])
            DFS(G, i);
}

// 将顶点 和对应的边输出
void ShowGraph(const ALGraph& G) {
    size_t size = G.vexnum;
    printf("vexnum = %zu, edgenum = %zu\n", size, G.edgenum);
    for(size_t i = 0; i < size; i++) {
        printf("vex = %zu\n", i);
        auto edge = G.vertices[i].firstEdge;
        while(edge) {
            printf("%zu weight = %d\n", edge->vertex, edge->info);
            edge = edge->next;
        }
        printf("==========\n");
    }
}

// 计算从 x 为起点到 其它顶点的最短路径
void Dijkstra(const ALGraph& G, const Vertex& x) {
    size_t size = G.vexnum;
    bool* known = (bool*)malloc(size * sizeof(bool));       // 存储是否已知最短
    int* cost = (int*)malloc(size * sizeof(int));           // 从 x 到 当前顶点的权值
    long* path = (long*)malloc(size * sizeof(long));        // 记录这个顶点的上一个顶点
    size_t current_vex = x.index;                           // 记录当前的顶点
    size_t min_weight_vex;                                  // 记录最小权值的顶点
    InfoType min_weight;                                    // 记录最小权值
    // 初始化
    for (int i = 0; i < size; i++) {
        known[i] = false;
        cost[i] = INT_MAX;
        path[i] = -1;
    }
    cost[x.index] = 0;
    path[x.index] = x.index;
    // 遍历所有顶点一次
    for(int i = 0; i < size; i++) {
        // 遍历 x 顶点中的所有边，更新，并且记录最小的边
        Edge* edge = G.vertices[current_vex].firstEdge;
        InfoType weight;
        // 更新 cost、path
        while(edge) {
            // 如果已知最小，直接跳过
            if(known[edge->vertex]){
                edge = edge->next;    
                continue;
            }
            weight = edge->info + cost[current_vex];
            // 如果比当前记录的要小，记录
            if( weight < cost[edge->vertex]) {
                cost[edge->vertex] = weight;
                path[edge->vertex] = current_vex;
            }
            edge = edge->next;
        }
        // 找到最小权值，并跳过本轮
        min_weight = INT_MAX;
        for(size_t j = 1; j < size; j++){
            if(known[j]) continue;
            if(cost[j] < min_weight) {
                min_weight = cost[j];
                min_weight_vex = j;
            }
        }
#if TEST
        printf("min = %zu\n",min_weight_vex);
#endif
        current_vex = min_weight_vex;
        known[current_vex] = true;      // 更新已知最短
    }
#if TEST
        for(size_t i = 0; i < size; i++)
            printf("known[%zu] = %d, cost[%zu] = %d, path[%zu] = %zu\n", i, known[i]?1:0, i, cost[i], i, path[i]);
#endif
    // 输出 x 到所有顶点的最短路径
    for(size_t i = 0; i < size; i++) {
        // 跳过自身
        if(i == x.index) continue;
        printf("%zu 到 %zu\n",x.index,i);
        if(path[i] == -1) {
            printf("不连通\n");
            continue;
        }
        size_t j = i;
        printf("%zu",i);
        while(path[j] != x.index) {
            j = path[j];
            printf(" <- %zu",j);
        }
        printf(" <- %zu\n",x.index);
    }
    free(known);
    free(cost);
    free(path);
}

size_t TopoSort[MaxVertexNum];

// 拓扑排序
bool TopologicalSort(const ALGraph& G) {
    size_t size = G.vexnum;
    size_t i, count = 0;
    size_t* degree = (size_t*)malloc(size * sizeof(size_t));
    for(i = 0; i < size; i++){
        
    }

    return count < size;
}