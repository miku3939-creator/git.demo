#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;
bool find(vector<int> &v, int l, int r, int k)
{
    if (l <= r)
    {
        int mid = (l + r) / 2;
        v.push_back(v[mid]);
        if (k == v[mid])
            return true;

        if (k < v[mid])
            return find(v, l, mid - 1, k);
        else
            return find(v, mid + 1, r, k);
    }
    else
        return false;
}

int main()
{
    ifstream in("in.txt");
    ofstream out("out.txt");
    int e, k;
    vector<int> v;
    in >> k;
    string line;
    getline(in, line);
    getline(in, line);
    stringstream ss(line);
    while (ss >> e)
    {
        v.push_back(e);
    }
    int r = v.size() - 1;
    if (find(v, 0, r, k))
        out << "True" << endl;
    else
        out << "False" << endl;
    for (int i = r + 1; i < v.size(); i++)
    {
        out << v[i] << ' ';
    }
    return 0;
}