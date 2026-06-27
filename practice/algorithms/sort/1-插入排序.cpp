#include <iostream>
#include <vector>
using namespace std;
void insertsort(vector<int> &v, int n)
{
    for (int i = 1; i < n; i++)
    {
        if (v[i] < v[i - 1])
        {
            int j = i - 1;
            int tmp = v[i];
            do
            {
                v[j + 1] = v[j];
                j--;
            } while (j >= 0 && v[j] > tmp);
            v[j + 1] = tmp;
        }
    }
}
//O(n^2)