/*给定n个整数x1，x2，…，xn，计算每对整数的差值|xi-xj|（1≤i＜j≤n），可以得到C(n，2)个差值，

现在你的任务是尽快找到这些差值的中位数。注意在此问题中，如果差值的个数m为偶数，则中位数定义为第m/2个最小数，

b例如m=6时需要求第3个最小数。

【输入形式】

     在每个测试用例中，第一行给出n，然后给出n个整数，分别代表x1，x2，…，xn（xi≤1，000，000，000，3≤n≤1，00，000）。

【输出形式】

     在单独的行中输出中位数

【样例输入】

4

1 3 2 4

【样例输出】

1

【样例说明】

     测试数据的文件名为in.txt

【评分标准】

    该题目有10个测试用例，每通过一个测试用例，得10分。
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

long long countPairs(vector<int> &v, int k)
{
    long long count = 0;
    int j = 0;
    int n = v.size();
    for (int i = 0; i < n; i++)
    {
        while (j < n && v[j] - v[i] <= k)
            j++;
        count += j - 1 - i;
    }
    return count;
}

int main()
{
    ifstream in("in.txt");
    int n;
    in >> n;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
        in >> v[i];

    sort(v.begin(), v.end());

    long long total = 1LL * n * (n - 1) / 2;
    long long k = total / 2;  // 中位数位置

    int l = 0, r = v[n - 1] - v[0];
    while (l < r)
    {
        int m = l + (r - l) / 2;
        if (countPairs(v, m) >= k)
            r = m;
        else
            l = m + 1;
    }

    cout << l << endl;
    return 0;
}