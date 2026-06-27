/*归并排序求逆序对
一、问题描述
给定一个整数数组，使用归并排序算法计算数组中的逆序对数量。

逆序对定义：对于数组中的两个元素a[i]和a[j]，如果i < j且a[i] > a[j]，则(a[i], a[j])构成一个逆序对。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素。

三、输出形式
输出一个整数，表示逆序对的数量。

四、样例输入

5
2 4 1 3 5
五、样例输出

3
六、样例说明
逆序对有：(2,1), (4,1), (4,3)，共3个。

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用vector。使用归并排序算法，O(n log n)时间复杂度。*/
#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int> &v, int l, int mid, int r, int &cnt)
{
    int i = l, j = mid + 1;
    int k = 0, n = r - l + 1;
    vector<int> t(n);
    while (i <= mid && j <= r)
    {
        if (v[i] > v[j])
        {
            t[k++] = v[j++];
            cnt+=mid-i+1;
        }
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

void mergesort(vector<int> &v, int l, int r, int &cnt)
{
    if (l < r)
    {
        int mid = (l + r) / 2;
        mergesort(v, l, mid, cnt);
        mergesort(v, mid + 1, r, cnt);
        merge(v, l, mid,r, cnt);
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
    int cnt = 0;
    mergesort(v, 0, n - 1, cnt);
    cout << cnt << endl;
    return 0;
}