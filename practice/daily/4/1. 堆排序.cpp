/*1. 堆排序
堆排序
一、问题描述
给定一个整数数组，使用堆排序算法将其按升序排列，输出排序后的数组。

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
可以使用vector。禁止使用STL堆和排序函数。必须手动实现堆。*/
#include <iostream>
#include <vector>
using namespace std;

void shiftdown(vector<int> &v, int l, int r)
{
    int i = l;
    int j = 2 * i + 1;
    int tmp = v[i];
    while (j <= r)
    {
        if (j < r && v[j] < v[j + 1])
            j++;
        if (v[j] > tmp)
        {
            v[i] = v[j];
            i = j;
            j = i * 2 + 1;
        }
        else
            break;
    }
    v[i] = tmp;
}

void heapsort(vector<int> &v, int n)
{
    for (int i = (n - 1) / 2; i >= 0; i--)
    {
        shiftdown(v, i, n - 1);
    }
    for (int i = n - 1; i > 0; i--)
    {
        swap(v[i], v[0]);
        shiftdown(v, 0, i - 1);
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
    heapsort(v, n);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}