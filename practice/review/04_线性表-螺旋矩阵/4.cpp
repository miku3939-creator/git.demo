#include <iostream>
#include <vector>
using namespace std;

/*void ma(int n, int a, int x, int y, vector<vector<int>> &v)
{
    if (n == 0)
        return;
    if (n == 1)
    {
        v[x][y] = a;
        return;
    }
    for (int i = y; i <=n + y - 1; i++)
        v[x][i] = a++;
    for (int i = x + 1; i <= n + x - 1; i++)
        v[i][y + n - 1] = a++;
    for (int i = y + n - 2; i >= y; i--)
        v[x + n - 1][i] = a++;
    for (int i = x + n - 2; i >= x + 1; i--)
        v[i][y] = a++;
    ma(n - 2, a, x + 1, y + 1, v);
}*/

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    while (cin >> n)
    {
        vector<vector<int>> matrix(n, vector<int>(n, 0));

        // 递归
        // ma(n, 1, 0, 0, matrix);

        // 迭代
        int m=n;
        int a = 1;
        int x = 0, y = 0;
        while (n > 0)
        {
            if (n == 1)
            {
                matrix[x][y] = a;
                break;
            }
            for (int i = y; i <= n + y - 1; i++)
                matrix[x][i] = a++;
            for (int i = x + 1; i <= n + x - 1; i++)
                matrix[i][y + n - 1] = a++;
            for (int i = y + n - 2; i >= y; i--)
                matrix[x + n - 1][i] = a++;
            for (int i = x + n - 2; i >= x + 1; i--)
                matrix[i][y] = a++;
            n -= 2;
            x ++;
            y ++;
        }

        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < m; j++)
            {
                cout << matrix[i][j] << ' ';
            }
            cout << endl;
        }
    }

    return 0;
}