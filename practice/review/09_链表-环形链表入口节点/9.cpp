#include <iostream>
#include <vector>
using namespace std;

struct node
{
    int val;
    node *next;
    node(int v) : val(v), next(nullptr) {}
};

struct list
{
    node *head;
    node *rear;
    list() : head(nullptr), rear(nullptr) {}

    void insert(int v)
    {
        if (head == nullptr)
        {
            head = new node(v);
            rear = head;
        }
        else
        {
            rear->next = new node(v);
            rear = rear->next;
        }
    }

    void makecycle(int p)
    {

        if (p == -1)
            return;
        node *q = head;
        while (p > 0)
        {
            q = q->next;
            p--;
        }
        rear->next = q;
    }
};

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    while (cin >> n)
    {
        int e;
        list l;
        for (int i = 0; i < n; i++)
        {
            cin >> e;
            l.insert(e);
        }
        int pos;
        cin >> pos;
        l.makecycle(pos);
        node *p = l.head;
        node *q = p;
        bool cycle = false;
        while (q->next != nullptr && q->next->next != nullptr)
        {
            p = p->next;
            q = q->next->next;
            if (p == q)
            {
                cycle = true;
                p = l.head;
                while (p != q)
                {
                    p = p->next;
                    q = q->next;
                }
                break;
            }
        }
        if (cycle)
            cout << p->val << endl;
        else
            cout << -1 << endl;
    }

    return 0;
}