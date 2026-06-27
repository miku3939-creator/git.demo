/*5. 计数排序
一、问题描述
给定一个非负整数数组，使用计数排序算法将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素（0 ≤ 元素 ≤ 1000）。

三、输出形式
输出排序后的数组，元素用空格分隔。

四、样例输入

8
5 2 8 1 9 3 7 4
五、样例输出

1 2 3 4 5 7 8 9
六、评分标准
共10个测试用例。

七、类库使用要求
可以使用vector。*/
#include <iostream>
#include <vector>
using namespace std;

void countsort(vector<int> &v, int m, int n)
{
    vector<int> count(m + 1, 0);
    for (int i = 0; i < n; i++)
    {
        count[v[i]]++;
    }
    int sum = 0;
    for (int i = 1; i <= m; i++)
    {
        count[i]+=count[i-1];
    }
    vector<int> t(n);
    for(int i=n-1;i>=0;i--){
        t[count[v[i]]-1]=v[i];
    }
v=t;
    
}
int main()
{
    int n;
    cin >> n;
    vector<int> v(n);
    int max = -1;
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
        if (v[i] > max)
            max = v[i];
    }
    countsort(v, max, n);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}