/*13. 冒泡排序
冒泡排序
一、问题描述
给定一个整数数组，使用冒泡排序算法将其按升序排列，输出排序后的数组。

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
void bubblesort(vector<int> &v, int n)
{
    for (int i = 0; i<n-1; i++)
    {
        for (int j = 0; j <n-i-1; j++){
            if(v[j]>v[j+1])swap(v[j],v[j+1]);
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
    bubblesort(v,n);
    for (int i = 0; i < n; i++)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
    return 0;
}