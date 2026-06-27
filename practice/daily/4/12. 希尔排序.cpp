/*12. 希尔排序
希尔排序
一、问题描述
给定一个整数数组，使用希尔排序算法将其按升序排列，输出排序后的数组。

希尔排序：插入排序的改进版，通过比较相距一定间隔的元素来工作，使元素能跨越多个位置移动。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素。

三、输出形式
输出排序后的数组，元素用空格分隔。

四、样例输入

6
5 2 8 1 9 3
五、样例输出

1 2 3 5 8 9
六、评分标准
共6个测试用例。

七、类库使用要求
可以使用vector。禁止使用STL排序函数。*/
#include <iostream>
#include <vector>
using namespace std;
void shellsort(vector<int> &v, int n)
{
    int d = n / 2;
    while (d > 0)
    {
        for (int i = d; i < n; i++)
        {
            if (v[i] < v[i - d])
            {
                int tmp = v[i];
                int j = i - d;
                do
                {
                    v[j + d] = v[j];
                    j -= d;
                } while (j >= 0 && v[j] > tmp);
                v[j + d] = tmp;
            }
        }
        d/=2;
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
    shellsort(v, n);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}