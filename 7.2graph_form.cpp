#include"7.1graph.h"
void initialize_graph(graph * g, bool dir)
{
    g->nvertices = 0; //обнуляем вершины
    g->nedges = 0; //обнуляем рёбра
    g->directed = dir; //присваиваем маркеру графа значение, переданное в качестве аргумента
    for(int i = 1; i <= MAXV; i++) //обнуляем массив степеней вершин
    {
        g->degree[i] = 0;
    }
    for(int i = 1; i<=MAXV; i++) //обнуляем массив ребер
    {
        g->edges[i] = nullptr;
    }
}
