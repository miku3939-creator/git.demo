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
        for (int i = 0; i < n; i++)
            cin >> nums[i];
        int val;
        cin >> val;
        int l = 0, r = 0;
        while (l<n&&r < n)
        {
            while (l<n&&nums[l] != val)
                l++;
            r = l + 1;
            while (r < n && nums[r] == val)
                r++;

            swap(nums[r], nums[l]);
        }
        cout << l << endl;
        for (int i = 0; i < l; i++)
        {
            cout << nums[i] << ' ';
        }
        cout << endl;
    }

    return 0;
}