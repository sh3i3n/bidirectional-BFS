#include "7.1graph.h"
#include<iostream>
#include<queue>
#include<stack>
using namespace std;
queue<int>  find_path(int vrtx, int * prntf, int * prnts, int st, int nd) //функция, востановления кратчайшего пути(после бфс)
{
    queue<int>path; //очередь, которая в будущем будет хранить путь
    stack<int> pathf; /*стэк для первого пути,
    он нужен нам, так как после бфс, мы передаём последний найденный элемент и его родителей, для поиска из start
    соответственно, чтобы спарсить это, нам нужен стек, к концу прохода по родителям на вершине будет start, в конце наш элемент*/
    int tmp = vrtx; //временная переменная, хранит номер текущей вершины
    while(tmp != st) //идём по массиву родителей, пока не дойдём до начальной вершины
    {   
        pathf.push(tmp);
        tmp = prntf[tmp];
    }
    pathf.push(st); //записываем старт, тк он не записался, при выходе из цикла
    while(!pathf.empty()) //записываем путь от старта до найденного пересечения в итоговую очередь
    //цикл продолжается, пока стек не будет пустым, поэтому, после добавления элемента в очередь удаляем его из стека
    {
        path.push(pathf.top());
        pathf.pop(); 
    }
    tmp = vrtx; //переназначаем временную переменную, чтобы начать запись второй части пути
    //tmp = st -> tmp = vrtx
    while(tmp != nd) /*родители вершины для bfs из end расположены так, как нам нужно
    из начала к концу, поэтому их можно сразу записать в очередь, без махинаций со стеком*/
    {
        tmp = prnts[tmp]; /*в первом while мы сначала записывали вершину, теперь же 
        сначала получаем родителя, а после записываем, сделано это, дабы не вписывать vrtx дважды
        также это позволяет записать end, в отличии от первого while'a, где нам пришлось отдельно добавлять start*/
        path.push(tmp);
    }
    return path; 
}
queue<int>  bfs(graph * g, int start, int end) //двунаправленный поиск,
//ищет кратчайший путь между двумя вершинами - start и end соответственно
{
    bool discvrdf[MAXV+1]{}; //обнаруженные вершины для первого поиска
    bool discvrds[MAXV+1]{}; //соответственно для второго
    int prntf[MAXV+1]; //родители, вершин первого поиска
    int prnts[MAXV+1]; //для второго
    if(start == end) //если вершины, между которыми ищем путь совпадают => путь равен этой вершине
    {
        queue<int> path;
        path.push(start);
        return path;
    }
    queue<int> qf, qs; //очереди для записи найденных вершин 
    int st, crntf, crnts, nd; /*st - рассматриваемая точка первого поиска,
    nd - второго, crntf - рассматриваемый сосед вершины st, nd - вершины nd*/
    edgenode * edgf, * edgs; //указатели на рёбра для первого и второго поисков
    qf.push(start); 
    qs.push(end);
    discvrdf[start] = 1;
    discvrds[end] = 1;
    int fsize, ssize; /*количества вершин на текущих уровнях поиска*/
    /*благодаря им, мы рассматриваем вершины уровнями, не переходя к следующему досрочно,
    что даёт нам уверенность, что первый найденный путь - кратчайший*/
    while(!qf.empty() && !qs.empty()) //цикл продолжается, пока очереди не пусты
    {
        fsize = qf.size(); 
        ssize = qs.size();
        for(int i = 0; i < fsize; i++)
        {
            st = qf.front(); //достаём элемент из очереди, помещаем в st
            qf.pop();
            edgf = g->edges[st]; //рассматриваем рёбра st
            while(edgf != nullptr)
            {
                crntf = edgf->y; 
                if(!discvrdf[crntf]) //если вершина ещё не обнаружена
                {
                    qf.push(crntf); //записываем в очередь 
                    discvrdf[crntf] = 1; 
                    prntf[crntf] = st; //записываем st, как родителя для вершины
                    if(discvrds[crntf]) //проверяем, есть ли пересечение со вторым поиском
                    {
                        return find_path(crntf, prntf, prnts, start, end); //вызываем функцию записи пути
                    }
                }
                edgf = edgf->next;
            }
        }
        for(int y = 0; y < ssize; y++) //аналогично первому поиску
        {
            nd = qs.front();
            qs.pop();
            edgs = g->edges[nd];
            while(edgs != nullptr)
            {
                crnts = edgs->y;
                if(!discvrds[crnts])
                {
                    qs.push(crnts);
                    discvrds[crnts] = 1;
                    prnts[crnts] = nd;
                    if(discvrdf[crnts])
                    {
                        return find_path(crnts, prntf, prnts, start, end);
                    }
                }
            edgs = edgs->next;
        }
    }
    }
    return queue<int>(); //если ничего не нашлось - возвращаем пустую очередь
}
int main()
{
    graph g{};
    read_graph(&g, false);
    int start, end;
    while (cin >> start >> end)
    {
        queue path = bfs(&g, start, end);
        if (path.empty())
        {
            cout << "no path" << endl;
            continue;
        }
        while (!path.empty())
        {
            cout << path.front();
            path.pop();
            if (!path.empty())
                cout << " -> ";
        }
        cout << endl;
    }
} 
