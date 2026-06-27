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
    v[i] = base;
    return i;
}
void _quicksort(vector<int> &v, int l, int r)
{
    if (l < r)
    {
        int i = partition(v, l, r);
        _quicksort(v, l, i - 1);
        _quicksort(v, i + 1, r);
    }
}
void quicksort(vector<int> &v, int n)
{
    _quicksort(v, 0, n - 1);
}
//O(nlog2n)