#include <iostream>
#include <vector>
using namespace std;

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    while (cin >> n)
    {
        vector<int> nums(n);
        int re = 0, cnt = 0;
        for (int i = 0; i < n; i++)
        {
            cin >> nums[i];
            if (cnt == 0)
            {
                re = nums[i];
                cnt++;
            }
            else
            {
                if (re == nums[i])
                    cnt++;
                else
                    cnt--;
            }
        }
        cout << re << endl;
    }

    return 0;
}