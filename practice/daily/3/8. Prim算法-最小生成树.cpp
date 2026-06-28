/*8. Prim算法-最小生成树
Prim算法-最小生成树
一、问题描述
给定一个带权无向连通图，使用Prim算法求最小生成树（MST）的总权重。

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
可以使用vector、priority_queue。使用堆优化的Prim算法。*/
#include <iostream>
#include <vector>
#include <queue>
#define maxv 1001
#define inf 0x3f3f3f3f
using namespace std;
vector<pair<int, int>> g[maxv];
using p = pair<int, int>;
int prim(int u, int n)
{
    priority_queue<p, vector<p>, greater<p>> q;
    vector<int> lowcost(n + 1, inf);
    vector<int> visited(n + 1);
    lowcost[u] = 0;
    visited[u] = 1;
    for (auto e : g[u])
    {
        q.push(e);
        int w = e.first;
        int v = e.second;
        lowcost[v] = w;
    }

    int sum = 0, cnt = 0;

    while (!q.empty())
    {
        auto e = q.top();
        q.pop();
        int w = e.first;
        int v = e.second;

        if (visited[v] != 0)
            continue;

        sum += w;
        cnt++;
        visited[v] = 1;
        for (auto e : g[v])
        {
            int w2 = e.first;
            int v2 = e.second;

            if (visited[v2] == 0 && w2<lowcost[v2])
            {
                lowcost[v2] =w2;
                q.push({w2, v2});
            }
        }
    }
    if (cnt < n - 1)
        return -1;
    return sum;
}

int main()
{
    int n, m, u, v, w;
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v >> w;
        g[u].push_back({w, v});
        g[v].push_back({w, u});
    }
    cout << prim(1, n) << endl;
    return 0;
}