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
        d /= 2;
    }
}
//O(n^1.3)