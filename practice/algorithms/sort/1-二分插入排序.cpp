#include <iostream>
#include <vector>
using namespace std;
void bininsertsort(vector<int> &v, int n)
{
    for (int i = 1; i < n; i++)
    {
        if (v[i] < v[i - 1])
        {
            int tmp = v[i];
            int l = 0, h = i - 1;
            while (l < h)
            {
                int m = (l + h) / 2;
                if (tmp < v[m])
                    h = m - 1;
                else
                    l = m + 1;
            }
            for (int j = i - 1; j >= h + 1; j--)
                v[j + 1] = v[j];
            v[h + 1] = tmp;
        }
    }
}
//O(n^2)