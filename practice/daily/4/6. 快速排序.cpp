/*


6. 快速排序
快速排序
一、问题描述
给定一个整数数组，使用快速排序算法将其按升序排列，输出排序后的数组。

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
共8个测试用例。

七、类库使用要求
可以使用vector。禁止使用STL排序函数。

*/
#include <iostream>
#include <vector>
using namespace std;

int partition(vector<int> &v, int l, int r)
{
    int base = v[l];
    int i = l, j = r;
    while (i < j)
    {
        while (i < j && v[j] > base)
            j--;
        if (i < j)
        {
            v[i] = v[j];
            i++;
        }
        while (i < j && v[i] <= base)
            i++;
        if (i < j)
        {
            v[j] = v[i];
            j--;
        }
    }
    v[i]=base;
    return i;
}
void quicksort(vector<int> &v,int l, int r)
{
    if (l < r)
    {
        int i = partition(v, l, r);
        quicksort(v, l, i - 1);
        quicksort(v, i + 1, r);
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
    quicksort(v, 0, n - 1);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}