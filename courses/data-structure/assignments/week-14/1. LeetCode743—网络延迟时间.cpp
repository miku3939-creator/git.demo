/*问题描述】


有N个网络结点，标记为1到N。给定一个列表times，表示信号经过有向边的传递时间，times[i]=(u，v，w)，其中u是源结点，v是目标结点，w是一个信号从源结点传递到目标结点的时间。现在我们向当前的结点K发送了一个信号，需要多久才能使所有结点都收到信号？如果不能使所有结点收到信号，返回-1。这里N的范围在[1，100]之间，K的范围在[1，N]之间，times的长度在[1，6000]之间，所有的边times[i]=(u，v，w)都有1≤u，v≤N且0≤w≤100。




要求设计满足题目要求的函数：

class Solution {
public:
 int networkDelayTime(vector<vector<int>>& times,int N,int K)
 {  …  }
};




【输入形式】

   输入网络结点的总个数N，以及信号发送的起始结点K。 然后输入时间列表，其中每一行给出了源结点、目标结点以及信号从源结点到目标结点锁需要的时间。


【输出形式】

    输出所有结点都收到信号需要花费的时间。



【样例输入】


4 2
2 1 1
2 3 1
3 4 1
【样例输出】

    2


【样例说明】

    时间列表对应的带权有向图如下图所示。网络有4个结点，信号从结点2开始传播，需要2个单位时间即可传递到所有的结点。测试数据存放在in.txt文件中。
















【评分标准】

    共10个测试用例，每通过一个测试得10分。*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
#define INF 0x3f3f3f3f
void Dijkstra(vector<vector<int>> g, int n, int v)
{
    vector<int> dist(n + 1); // 存原点到每个点的最短距离
    vector<int> flag(n + 1); // 标记是否已确定
    for (int i = 1; i <= n; i++)
    {
        if (g[v][i] == 0)
        {
            if (v == i)
                dist[i] = 0;
            else
                dist[i] = INF;
        }
        else
            dist[i] = g[v][i];
        flag[i] = 0;
    }
    flag[v] = 1;
    dist[v] = 0;
    // 每次找离原点最近的点
    for (int i = 1; i < n; i++)
    {
        int min = INF; // 存最小值
        int k = -1;    // 最小值对应的点
        for (int j = 1; j <= n; j++)
        {
            if (flag[j] == 0 && dist[j] < min)
            {
                min = dist[j];
                k = j;
            }
        }
        if (k == -1)
            break; // 防止不连通导致越界
        flag[k] = 1;
        for (int j = 1; j <= n; j++)
        {
            if (flag[j] == 0 && g[k][j] != 0 && dist[k] + g[k][j] < dist[j])
            {
                dist[j] = dist[k] + g[k][j];
            }
        }
    }
    int max = -1;
    for (int j = 1; j <= n; j++)
    {
        if (dist[j] == INF)
        {
            cout << -1 << endl;
            return;
        }
        if (dist[j] != INF && dist[j] > max)
        {
            max = dist[j];
        }
    }
    cout << max << endl;
}
int main()
{
    ifstream in("in.txt");
    int n, sv, u, v, w;
    in >> n >> sv;
    in.ignore();
    vector<vector<int>> g(n + 1, vector<int>(n + 1, INF));
    string line;
    while (getline(in, line))
    {
        stringstream ss(line);
        ss >> u >> v >> w;
        g[u][v] = w;
    }
    Dijkstra(g, n, sv);

    return 0;
}
