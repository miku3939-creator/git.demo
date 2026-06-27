/*【问题描述】B地区现有编号为0～N-1的N个村庄及M条双向公路，地震后村庄需逐步重建，公路保持完好。规则为：仅连接两个均已重建村庄的公路可通行，且仅能抵达已重建村庄。现有Q次查询，每次询问：第t天时，从村庄x到村庄y的最短路径长度为多少。

规则如下：

① 村庄i在第ti天完成重建，重建当日即可通行；若t<ti，则该村庄未重建、不可通行。仅连接两个均已重建村庄的公路可使用，每条公路长度不超过10000。

②若起点x或终点y未重建，或二者在仅使用已重建村庄的前提下无通路，输出−1。

③各村庄重建时间ti非递减（ti≥0，ti=0表示初始即可通车），查询时间t同样非递减。

④数据范围：N≤100，M≤500，Q≤100。

【输入形式】键盘输入：

第一行输入两个正整数N、M，分别表示村庄总数与公路条数。

第二行输入N个非负整数ti，依次表示编号0～N−1村庄的重建完成时间，数据保证ti非递减。

接下来M行，每行输入三个非负整数i、j、w，表示村庄i与j之间存在一条长度为w的双向道路，其中w≤10000，保证i≠j且任意两村庄间至多一条公路。

随后一行输入一个正整数Q，表示查询次数。

接下来Q行，每行输入三个非负整数x、y、t，表示询问第t天时从村庄x到y的最短路径长度，查询时间t非递减。

【输出形式】输出共 Q 行，对每一个询问(x,y,t)输出对应的答案，即在第 t 天，从村庄 x 到村庄 y 的最短路径长度为多少。如果经过若干个已重建完成的村庄，在第 t 天无法找到从 x 村庄到 y 村庄的路径，或者村庄 x 或村庄 y 在第t 天仍未修复完成，则输出-1。

【样例输入】


4 5
1 2 3 4
0 2 1
2 3 1
3 1 2
2 1 4
0 3 5
4
2 0 2
0 1 2
0 1 3
0 1 4

【样例输出】

-1

-1

5

4*/
#include <iostream>
#include <vector>
#include <algorithm>
#define inf 0x3f3f3f3f
using namespace std;

int main()
{
    int n, m, u, v, q;

    cin >> n >> m;

    vector<int> ti(n);
    for (int i = 0; i < n; i++)
    {
        cin >> ti[i];
    }

    vector<vector<int>> g(n, vector<int>(n, inf));
    for (int i = 0; i < n; i++)
        g[i][i] = 0;
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v;
        cin >> g[u][v];
        g[v][u] = g[u][v];
    }

    vector<int> order(n);
    for (int i = 0; i < n; i++)
    {
        order[i] = i;
    }

    sort(order.begin(), order.end(), [&](int a, int b)
         { return ti[a] < ti[b]; });

    vector<vector<int>> dist = g;

    cin >> q;
    int index = 0;
    while (q--)
    {
        int x, y, t;
        cin >> x >> y >> t;
        if (ti[x] > t || ti[y] > t)
        {
            cout << -1 << endl;
            continue;
        }

        while (index < n && ti[order[index]] <= t)
        {
            int k = order[index];
            index++;

            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                {
                    if (dist[i][k] == inf || dist[k][j] == inf)
                        continue;
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
        }

        if (dist[x][y] == inf)
            cout << -1 << endl;
        else
            cout << dist[x][y] << endl;
    }
    return 0;
}