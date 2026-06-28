/*一、问题描述
给定一个无向图，从指定节点s开始进行广度优先搜索（BFS），输出遍历顺序。

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 1000, 1 ≤ m ≤ 10000），表示节点数和边数。
接下来m行，每行两个整数u和v，表示节点u和v之间有一条边。
最后一行输入一个整数n，表示广度优先遍历的起点。

三、输出形式
输出BFS遍历顺序，节点编号用空格分隔。

四、样例输入

6 7
1 2
1 3
2 4
2 5
3 5
4 6
5 6
1
五、样例输出

1 2 3 4 5 6
六、样例说明
图结构：

1 -- 2 -- 4 -- 6
|    |    |
3 -- 5 --
BFS遍历（从1开始，邻接点按编号升序）：

访问1，队列[1]

弹出1，访问其邻接点2、3，队列[2,3]

弹出2，访问其未访问邻接点4、5，队列[3,4,5]

弹出3，其邻接点1、5都已访问，队列[4,5]

弹出4，访问其未访问邻接点6，队列[5,6]

弹出5，其邻接点都已访问，队列[6]

弹出6

七、评分标准
共6个测试用例。

八、类库使用要求
可以使用vector、queue。必须手动实现BFS。*/
#include <iostream>
#include <vector>
#include <queue>
#define maxv 1001
using namespace std;
vector<int> g[maxv];
int s[maxv];
void bfs(int u)
{
    if (s[u] == 0)
    {
        s[u] = 1;
        cout << u << ' ';
        queue<int> q;
        q.push(u);
        while (!q.empty())
        {
            int w = q.front();
            q.pop();
            for (int v : g[w])
            {
                if (s[v] == 0)
                {
                    q.push(v);
                    cout << v << ' ';
                    s[v] = 1;
                }
            }
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    int u, v;
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int b;
    cin >> b;
    bfs(b);
    for (int i = 1; i <= n; i++)
    {
        bfs(i);
    }
    cout << endl;
    return 0;
}