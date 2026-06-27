/*1. 拓扑排序-DFS实现
一、问题描述
给定一个有向无环图（DAG），使用DFS算法进行拓扑排序，输出一个合法的拓扑序（逆后序）。如果图中有环，输出 -1。

二、输入形式
第一行输入两个正整数 n 和 m（1 ≤ n ≤ 10000, 0 ≤ m ≤ 100000），表示节点数和边数。
节点编号从 0 到 n-1。
接下来 m 行，每行两个整数 u 和 v，表示从 u 到 v 有一条有向边。

三、输出形式
如果存在合法的拓扑序，输出 n 个整数，表示拓扑排序结果（逆后序），相邻整数之间用一个空格隔开。

如果图中存在环，输出 -1。

四、样例输入
6 6
0 1
0 2
1 3
2 3
3 4
3 5
五、样例输出
0 2 1 3 5 4
六、样例说明
DFS后序遍历结果，然后逆序得到拓扑序。

七、评分标准
共8个测试用例。

八、类库使用要求
可以使用 vector。*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> G[10005];
vector<int> topo;
int state[10005];
bool hasCycle=false;

void dfs(int u)
{
    state[u]=1;

    for(int v:G[u])
    {
        if(state[v]==0)
        {
            dfs(v);

            if(hasCycle)
                return;
        }
        else if(state[v]==1)
        {
            hasCycle=true;
            return;
        }
    }

    state[u]=2;

    topo.push_back(u);
}

int main()
{
    int n,m;
    cin>>n>>m;

    for(int i=0;i<m;i++)
    {
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
    }

    for(int i=0;i<n;i++)
    {
        if(state[i]==0)
        {
            dfs(i);

            if(hasCycle)
            {
                cout<<-1<<endl;
                return 0;
            }
        }
    }

    reverse(topo.begin(),topo.end());

    for(int i=0;i<topo.size();i++)
    {
        if(i) cout<<" ";
        cout<<topo[i];
    }

    return 0;
}
