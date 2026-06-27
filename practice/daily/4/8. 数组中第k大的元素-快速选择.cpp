/*8. 数组中第k大的元素-快速选择
数组中第k大的元素-快速选择
一、问题描述
给定一个整数数组和一个整数k，使用快速选择算法（Quick Select）找出数组中第k大的元素。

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
六、评分标准
共10个测试用例。

七、类库使用要求
可以使用vector。使用快速选择算法，平均O(n)时间复杂度。*/
#include <iostream>
#include <vector>
using namespace std;
int partition(vector<int> &v, int l, int r)
{
    int base = v[r];
    int i = l, j = r;
    while (i < j)
    {
        while (i < j && v[i] > base)
            i++;
        if (i < j)
            v[j--] = v[i];
        while (i < j && v[j] <= base)
            j--;
        if (i < j)
            v[i++] = v[j];
    }
    v[i] = base;
    return i;
}
int findk(vector<int> &v, int l, int r, int k)
{
    int i = partition(v, l, r);
    if (k - 1 == i)
        return v[k - 1];
    if (k - 1 < i)
        return findk(v, l, i - 1, k);
    else
        return findk(v, i + 1, r, k);
}
int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    cout << findk(v, 0, n - 1, k) << endl;
    return 0;
}