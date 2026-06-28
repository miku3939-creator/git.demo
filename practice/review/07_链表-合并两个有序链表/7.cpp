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
};
int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    while (cin >> n)
    {
        list l1, l2;
        int e;
        for (int i = 0; i < n; i++)
        {
            cin >> e;
            l1.insert(e);
        }

        int m;
        cin >> m;

        for (int i = 0; i < m; i++)
        {
            cin >> e;
            l2.insert(e);
        }
        node dummy(-1);
        node *k = &dummy;
        node *p = l1.head;
        node *q = l2.head;
        while (p != nullptr && q != nullptr)
        {
            if (p->val < q->val)
            {
                k->next = p;
                p = p->next;
            }
            else
            {
                k->next = q;
                q = q->next;
            }
            k = k->next;
        }
        if (p != nullptr)
            k->next = p;
        if (q != nullptr)
            k->next = q;
        k = dummy.next;
        while (k != nullptr)
        {
            cout << k->val << ' ';
            k=k->next;
        }
        cout << endl;
    }

    return 0;
}