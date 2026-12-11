#include<iostream>
#include<cstdlib>
using namespace std;
constexpr int MAXV = 100;
struct edgenode
{
    int y; //вершина, в которую ведёт ребро
    int weight; //вес ребра(может не быть)
    edgenode *next; //следующее ребро из этой же вершины
};
struct graph
{
    edgenode *edges[MAXV+1]; //массив рёбер каждой вершины графа
    int degree[MAXV+1]; //массив степеней каждой вершины графа
    int nvertices; //кол-во вершин графа
    int nedges; //кол-во ребер графа
    bool directed; //маркер ориентированности графа
};
#include"7.3graph_read.cpp"
#include"7.5print_graph.cpp"