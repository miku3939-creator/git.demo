/*2. 归并排序-递归
归并排序-递归
一、问题描述
给定一个整数数组，使用归并排序算法（递归实现）将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素。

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
可以使用vector。禁止使用STL排序函数。*/
#include <iostream>
#include <vector>
using namespace std;
void merge(vector<int> &v, int l, int mid, int r)
{
    int i = l, j = mid + 1;
    int k = 0, n = r - l + 1;
    vector<int> t(n);
    while (i <= mid && j <= r)
    {
        if (v[i] > v[j])
            t[k++] = v[j++];
        else
            t[k++] = v[i++];
    }
    while (i <= mid)
    {
        t[k++] = v[i++];
    }
    while (j <= r)
    {
        t[k++] = v[j++];
    }
    for (int i = 0; i < n; i++)
    {
        v[i + l] = t[i];
    }
}

void mergesort(vector<int> &v, int l, int r)
{
    if (l < r)
    {
        int mid = (l + r) / 2;
        mergesort(v, l, mid);
        mergesort(v, mid + 1, r);
        merge(v, l, mid, r);
    }
}
int main()
{

    int n;
    cin >> n;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    mergesort(v, 0, n - 1);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}
