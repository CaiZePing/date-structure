#include "adjacencyList.hpp"
#include <iostream>

int main() {
    ALGraph G;
    InitGraph(G);

    const std::string names[] = {"A", "B", "C", "D", "E", "F", "G" , "H"};
    G.vexnum = sizeof(names) / sizeof(names[0]);
    for (size_t i = 0; i < G.vexnum; ++i) {
        G.vertices[i].index = i;
        G.vertices[i].data = names[i];
    }
#if Dijkstra
    AddEdge(G, G.vertices[0], G.vertices[3], 5);
    AddEdge(G, G.vertices[0], G.vertices[2], 3);
    AddEdge(G, G.vertices[0], G.vertices[1], 1);
    AddEdge(G, G.vertices[1], G.vertices[6], 2);
    AddEdge(G, G.vertices[1], G.vertices[2], 4);
    AddEdge(G, G.vertices[1], G.vertices[0], 1);
    AddEdge(G, G.vertices[2], G.vertices[6], 9);
    AddEdge(G, G.vertices[2], G.vertices[5], 5);
    AddEdge(G, G.vertices[2], G.vertices[1], 4);
    AddEdge(G, G.vertices[2], G.vertices[0], 3);
    AddEdge(G, G.vertices[3], G.vertices[7], 8);
    AddEdge(G, G.vertices[3], G.vertices[5], 6);
    AddEdge(G, G.vertices[3], G.vertices[0], 5);
    AddEdge(G, G.vertices[4], G.vertices[6], 2);
    AddEdge(G, G.vertices[5], G.vertices[7], 4);
    AddEdge(G, G.vertices[5], G.vertices[6], 3);
    AddEdge(G, G.vertices[5], G.vertices[3], 6);
    AddEdge(G, G.vertices[5], G.vertices[2], 5);
    AddEdge(G, G.vertices[6], G.vertices[5], 3);
    AddEdge(G, G.vertices[6], G.vertices[4], 2);
    AddEdge(G, G.vertices[6], G.vertices[2], 9);
    AddEdge(G, G.vertices[6], G.vertices[1], 2);
    AddEdge(G, G.vertices[7], G.vertices[5], 4);
    AddEdge(G, G.vertices[7], G.vertices[3], 8);

    Dijkstra(G, G.vertices[0]);
#endif

#if 1

#endif

#if TEST
    ShowGraph(G);
#endif

    // std::cout << "BFS 遍历结果：" << std::endl;
    // BFSTraverse(G);
    // std::cout << "DFS 遍历结果：" << std::endl;
    // DFSTraverse(G);

    DestroyGraph(G);
    return 0;
}
