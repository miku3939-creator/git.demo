#include <iostream>
#include <string>
using namespace std;
struct node
{
    int val;
    node *lc;
    node *rc;
    node(int v) : val(v), lc(nullptr), rc(nullptr) {}
};
node *insert(node *r, int v)
{
    if (r == nullptr)
        r = new node(v);
    if (v < r->val)
        r->lc = insert(r->lc, v);
    else if (v > r->val)
        r->rc = insert(r->rc, v);
    return r;
}

bool find(node *r, int v)
{
    node *p = r;
    while (p != nullptr)
    {
        if (p->val == v)
            return true;
        else if (v < p->val)
            p = p->lc;
        else
            p = p->rc;
    }
    return false;
}

node *getmin(node *r)
{
    node *p = r;
    while (p != nullptr && p->lc != nullptr)
        p = p->lc;
    return p;
}

node *getmax(node *r)
{
    node *p = r;
    while (p != nullptr && p->rc != nullptr)
        p = p->rc;
    return p;
}

node *del(node *r, int v, bool &flag)
{
    if (r == nullptr)
    {
        flag = false;
        return nullptr;
    }
    if (v < r->val)
        r->lc = del(r->lc, v, flag);
    else if (v > r->val)
        r->rc = del(r->rc, v, flag);
    else
    {
        flag = true;
        if (r->lc == nullptr)
        {
            node *t = r->rc;
            delete r;
            return t;
        }
        else if (r->rc == nullptr)
        {
            node *t = r->lc;
            delete r;
            return t;
        }

        node *d = getmin(r->rc);
        r->val = d->val;
        bool dummy = false;
        r->rc = del(r->rc, d->val, dummy);
    }
    return r;
}
int main()
{
    int n, v;
    cin >> n;
    string s;
    node *r = nullptr;
    for (int i = 0; i < n; i++)
    {
        cin >> s;
        if (s == "INSERT")
        {
            cin >> v;
            r = insert(r, v);
        }
        else if (s == "DELETE")
        {
            bool flag = false;
            cin >> v;
            r = del(r, v, flag);
            if (!flag)
                cout << "NOT FOUND" << endl;
        }
        else if (s == "FIND")
        {
            cin >> v;
            if (find(r, v))
                cout << "YES" << endl;
            else
                cout << "NO" << endl;
        }
        else if (s == "MIN")
        {
            node *p = getmin(r);
            if (!p)
                cout << "EMPTY" << endl;
            else
            {
                cout << p->val << endl;
            }
        }
        else if (s == "MAX")
        {
            node *p = getmax(r);
            if (!p)
                cout << "EMPTY" << endl;
            else
            {
                cout << p->val << endl;
            }
        }
    }
    return 0;
}