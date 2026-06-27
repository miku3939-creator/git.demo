/*14. 插入排序
插入排序
一、问题描述
给定一个整数数组，使用插入排序算法将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 10000），表示数组长度。
第二行输入n个整数，表示数组元素。

三、输出形式
输出排序后的数组，元素用空格分隔。

四、样例输入

6
5 2 8 1 9 3
五、样例输出

1 2 3 5 8 9
六、评分标准
共4个测试用例。

七、类库使用要求
可以使用vector。禁止使用STL排序函数。*/
#include <iostream>
#include <vector>
using namespace std;
void insertsort(vector<int> &v, int n)
{
    for (int i = 1; i < n; i++)
    {
        if (v[i] < v[i - 1])
        {
            int tmp = v[i];
            int j = i - 1;
            do
            {
                v[j + 1] = v[j];
                j--;
            } while (j >= 0 && v[j] > tmp);
            v[j + 1] = tmp;
        }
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
    insertsort(v, n);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}