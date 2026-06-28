#include <iostream>
#include <vector>
using namespace std;

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int m, n;
    while (cin >> m >> n)
    {
        vector<int> A(m + n);
        for (int i = 0; i < m + n; i++)
            cin >> A[i];
        vector<int> B(n);
        for (int i = 0; i < n; i++)
            cin >> B[i];
        if (m == 0)
        {
            for (int i = 0; i < n; i++)
                A[i] = B[i];
            for (int i = 0; i < m + n; i++)
                cout << A[i] << ' ';
            cout << endl;
            continue;
        }
        int i = m - 1, j = n - 1, k = m + n - 1;
        while (i >= 0 && j >= 0)
        {
            if (A[i] > B[j])
                swap(A[k--], A[i--]);
            else
                swap(A[k--], B[j--]);
        }
        while (j >= 0)
        {
            swap(A[k--], B[j--]);
        }
        for (int i = 0; i < m + n; i++)
            cout << A[i] << ' ';
        cout << endl;
    }

    return 0;
}