/*12. Dijkstra算法-单源最短路径
Dijkstra算法-单源最短路径
一、问题描述
给定一个带权有向图和一个源点，使用Dijkstra算法求从源点到所有其他节点的最短路径长度。如果无法到达，输出-1。

二、输入形式
第一行输入三个正整数n、m、s（1 ≤ n ≤ 1000, 1 ≤ m ≤ 100000），表示节点数、边数和源点。
接下来m行，每行三个整数u、v、w，表示从u到v有一条权重为w的有向边。

三、输出形式
输出n个整数，表示从源点到每个节点（1到n）的最短路径长度。如果无法到达，输出-1。

四、样例输入

5 6 1
1 2 2
1 3 4
2 3 1
2 4 7
3 4 3
4 5 1
五、样例输出

0 2 3 6 7
六、样例说明
从节点1出发：

到1：0

到2：2（1→2）

到3：3（1→2→3）

到4：6（1→2→3→4）

到5：7（1→2→3→4→5）

七、评分标准
共10个测试用例。

测试用例1-5：小图，朴素Dijkstra可过

测试用例6-10：大图，要求堆优化Dijkstra

八、类库使用要求
可以使用vector、priority_queue。必须使用堆优化的Dijkstra算法。*/
#include <iostream>
#include <queue>
#include <vector>
#define maxv 1001
#define inf 0x3f3f3f3f
using namespace std;
using p = pair<int, int>;
void dijkstra(vector<vector<int>> &g, int n, int s)
{
    vector<int> dist(n + 1);
    vector<int> flag(n + 1, 0);
    priority_queue<p, vector<p>, greater<p>> q;
    for (int i = 1; i <= n; i++)
    {
        dist[i] = g[s][i];
        q.push({dist[i], i});
    }
    flag[s] = 1;
    while (!q.empty())
    {
        auto a = q.top();
        q.pop();

        int v = a.second;
        int w = a.first;

        if (flag[v] == 0)
        {
            flag[v] = 1;
            for (int i = 1; i <= n; i++)
            {
                if (flag[i] == 0 && dist[i] > w + g[v][i])
                {
                    dist[i] = w + g[v][i];
                    q.push({dist[i], i});
                }
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (flag[i] == 0)
            cout << -1 << ' ';
        else
            cout << dist[i] << ' ';
    }
}
int main()
{
    int n, m, s, u, v, w;
    cin >> n >> m >> s;
    vector<vector<int>> g(n + 1, vector<int>(n + 1, inf));
    for (int i = 0; i < n + 1; i++)
        g[i][i] = 0;
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v >> w;
        g[u][v] = w;
    }
    dijkstra(g, n, s);
    return 0;
}