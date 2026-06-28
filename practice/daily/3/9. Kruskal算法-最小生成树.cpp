/*9. Kruskal算法-最小生成树
Kruskal算法-最小生成树
一、问题描述
给定一个带权无向连通图，使用Kruskal算法求最小生成树（MST）的总权重。

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 1000, 1 ≤ m ≤ 100000），表示节点数和边数。
接下来m行，每行三个整数u、v、w，表示节点u和v之间有一条权重为w的边。

三、输出形式
输出一个整数，表示最小生成树的总权重。如果图不连通，输出-1。

四、样例输入

4 5
1 2 1
1 3 4
2 3 2
2 4 5
3 4 3
五、样例输出

6
六、样例说明
最小生成树包含边：(1,2,1), (2,3,2), (3,4,3)
总权重 = 1 + 2 + 3 = 6

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用vector、algorithm。必须实现并查集。*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
struct edge
{
    int u, v, w;
    edge(int u, int v, int w) : u(u), v(v), w(w) {}
};

int find(vector<int> &e, int x)
{
    if (e[x] == x)
        return x;
    else
        return e[x] = find(e, e[x]);
}

int kruskal(vector<edge> &e, int n)
{
    sort(e.begin(), e.end(), [](edge &a, edge &b)
         { return a.w < b.w; });
    vector<int> p(n + 1);
    for (int i = 0; i < n; i++)
    {
        p[i] = i;
    }
    int sum = 0, cnt = 0;
    for (auto x : e)
    {
        int u = x.u;
        int v = x.v;
        if (p[u] != p[v])
        {
            p[v] = p[u];
            sum += x.w;
            cnt++;
        }
    }
    if (cnt < n - 1)
        return -1;
    return sum;
}

int main()
{
    int n, m;
    int u, v, w;
    cin >> n >> m;
    vector<edge> e;
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v >> w;
        e.push_back(edge(u, v, w));
    }

    cout << kruskal(e, n) << endl;
    return 0;
}