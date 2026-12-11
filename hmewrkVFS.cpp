#include<queue>
#include<stack>
#include "7.1graph.cpp"
using namespace std;
queue<int>  find_path(int vrtx, int * prntf, int * prnts, int st, int nd)
{
    queue<int>path;
    stack<int> pathf;
    int tmp = vrtx;
    while(tmp != st)
    {   
        pathf.push(tmp);
        tmp = prntf[tmp];
    }
    pathf.push(st);
    while(!pathf.empty())
    {
        path.push(pathf.top());
        pathf.pop();
    }
    tmp = vrtx;
    while(tmp != nd)
    {
        tmp = prnts[tmp];
        path.push(tmp);
    }
    return path;
}
queue<int>  bfs(graph * g, int start, int end)
{
    bool discvrdf[MAXV+1]{};
    bool discvrds[MAXV+1]{};
    int prntf[MAXV+1];
    int prnts[MAXV+1];
    if(start == end)
    {
        queue<int> path;
        path.push(start);
        return path;
    }
    queue<int> qf, qs;
    int st, crntf, crnts, nd;
    edgenode * edgf, * edgs;
    qf.push(start);
    qs.push(end);
    discvrdf[start] = 1;
    discvrds[end] = 1;
    int fsize, ssize;
    while(!qf.empty() && !qs.empty())
    {
        fsize = qf.size();
        ssize = qs.size();
        for(int i = 0; i < fsize; i++)
        {
            st = qf.front();
            qf.pop();
            edgf = g->edges[st];
            while(edgf != nullptr)
            {
                crntf = edgf->y;
                if(!discvrdf[crntf])
                {
                    qf.push(crntf);
                    discvrdf[crntf] = 1;
                    prntf[crntf] = st;
                    if(discvrds[crntf])
                    {
                        return find_path(crntf, prntf, prnts, start, end);
                    }
                }
                edgf = edgf->next;
            }
        }
        for(int y = 0; y < ssize; y++)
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
    return queue<int>();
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
