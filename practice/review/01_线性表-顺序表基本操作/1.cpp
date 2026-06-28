#include <iostream>
#include <vector>
using namespace std;

int main() {
    freopen("input.txt", "r", stdin);
    if (freopen("input.txt", "r", stdin) == NULL) {
    cout << "无法打开 input.txt" << endl;
    return 1;
}
    freopen("output1.txt", "w", stdout);

    int n;
    while (cin >> n) {
        vector<int> seq;

        for (int i = 0; i < n; i++) {
            string op;
            cin >> op;

            if (op == "INSERT") {
                int pos, val;
                cin >> pos >> val;

                seq.insert(seq.begin() + pos, val);
                cout << seq.size() << endl;

            } else if (op == "DELETE") {
                int pos;
                cin >> pos;

                cout << seq[pos] << endl;
                seq.erase(seq.begin() + pos);

            } else if (op == "SEARCH") {
                int val;
                cin >> val;

                bool found = false;
                for (int i = 0; i < seq.size(); i++) {
                    if (seq[i] == val) {  
                        cout << i << endl;
                        found = true;
                        break;  
                    }
                }
                if (!found) {
                    cout << -1 << endl;
                }
            }
        }
    }

    return 0;
}