/*一、问题描述
给定一个无向图，从给定节点开始进行深度优先搜索（DFS），输出遍历顺序。

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 1000, 1 ≤ m ≤ 10000），表示节点数和边数。
接下来m行，每行两个整数u和v，表示节点u和v之间有一条边。
最后一行输入一个整数s，表示遍历开始的起点。

三、输出形式
输出DFS遍历顺序，节点编号用空格分隔。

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

1 2 4 6 5 3
六、样例说明
图结构：

1 -- 2 -- 4 -- 6
|    |    |
3 -- 5 --
DFS遍历（从1开始，邻接点按编号升序）：

访问1，标记为已访问

访问1的未访问邻接点中最小编号2

访问2的未访问邻接点中最小编号4

访问4的未访问邻接点中最小编号6

访问6的未访问邻接点中最小编号5（2和4已访问）

访问5的未访问邻接点中最小编号3

七、评分标准
共6个测试用例。

八、类库使用要求
可以使用vector。必须手动实现DFS递归或迭代。*/
#include <iostream>
#include <vector>
#define maxv 1001
using namespace std;
vector<int> g[maxv];
int s[maxv];
void dfs(int u)
{
    if (s[u]==0)
    {
        s[u] = 1;
        cout << u << ' ';
        for (int v : g[u])
        {
            if (s[v] == 0)
                dfs(v);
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
    int b;cin>>b;
    dfs(b);
    for (int i = 1; i <= n; i++)
    {
        dfs(i);
    }
    cout << endl;
    return 0;
}