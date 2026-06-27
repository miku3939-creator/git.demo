/*2. 关键路径-AOE网
一、问题描述
给定一个AOE网（Activity On Edge network），求关键路径的长度。

AOE网定义：

有向无环图，边表示活动，边的权重表示活动持续时间

节点表示事件，源点是入度为0的节点，汇点是出度为0的节点

关键路径是从源点到汇点的最长路径

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 1000, 1 ≤ m ≤ 10000），表示节点数和边数。
接下来m行，每行三个整数u、v、w，表示从u到v有一条权重为w的边（活动持续时间为w）。

三、输出形式
输出一个整数，表示关键路径的长度（从源点到汇点的最长距离）。如果图中有环，输出"IMPOSSIBLE"。

四、样例输入

6 8
1 2 3
1 3 2
2 4 2
2 5 3
3 4 4
3 5 3
4 6 2
5 6 1
五、样例输出

8
六、样例说明
关键路径：1→2→5（3+3=6）或者1→3→4（2+4=6）...
实际上最长路径是1→2→5... 计算得最长路径为8（1→3→4→6 = 2+4+2=8）

七、评分标准
共6个测试用例。

八、类库使用要求
可以使用vector、queue。*/
#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
using namespace std;

struct Edge {
    int to;
    int w;
};

int main() {
    ifstream in("in.txt"); // 输入文件
    if (!in) {
        cerr << "无法打开文件 in.txt" << endl;
        return 1;
    }

    int n, m;
    in >> n >> m;

    vector<vector<Edge>> G(n + 1);
    vector<int> indegree(n + 1, 0);
    vector<int> outdegree(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        in >> u >> v >> w;
        G[u].push_back({v, w});
        indegree[v]++;
        outdegree[u]++;
    }

    // 拓扑排序
    queue<int> q;
    vector<int> topo;
    for (int i = 1; i <= n; i++) {
        if (indegree[i] == 0) q.push(i);
    }

    vector<int> dist(n + 1, 0); // 最长路径
    int countVisited = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        countVisited++;

        for (auto &e : G[u]) {
            int v = e.to;
            dist[v] = max(dist[v], dist[u] + e.w);
            indegree[v]--;
            if (indegree[v] == 0) q.push(v);
        }
    }

    if (countVisited < n) {
        cout << "IMPOSSIBLE" << endl; // 有环
        return 0;
    }

    // 找出汇点最长路径
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (outdegree[i] == 0)
            ans = max(ans, dist[i]);
    }

    cout << ans << endl;

    return 0;
}