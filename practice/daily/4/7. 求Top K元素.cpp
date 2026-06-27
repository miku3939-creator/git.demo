/*7. 求Top K元素
求Top K元素
一、问题描述
给定一个整数数组和一个整数k，找出数组中第k大的元素。

二、输入形式
第一行输入两个正整数n和k（1 ≤ k ≤ n ≤ 100000），表示数组长度和k值。
第二行输入n个整数，表示数组元素。

三、输出形式
输出第k大的元素。

四、样例输入

6 2
3 2 1 5 6 4
五、样例输出

5
六、样例说明
数组排序后：[1, 2, 3, 4, 5, 6]
第2大的元素是5。

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用vector、priority_queue。要求O(n log k)时间复杂度。*/
#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int main()
{
    priority_queue<int, vector<int>, greater<int>> q;
    int n, k, e;
    cin >> n;
    cin>>k;
    for (int i = 0; i < n; i++)
    {
        cin >> e;
        q.push(e);
        if (q.size() > k)
            q.pop();
    }
    cout<<q.top()<<endl;
    return 0;
}