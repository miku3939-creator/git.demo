#include <iostream>
#include <vector>
using namespace std;

struct node
{
    int v;
    node *next;
    node(int v) : v(v), next(nullptr) {}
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
    void reverse()
    {
        node *p = nullptr, *c = head, *n = c->next;
        while (n != nullptr)
        {
            c->next = p;
            p = c;
            c = n;
            n = n->next;
        }
        c->next = p;
        head = c;
    }

    void print()
    {
        node *p = head;
        while (p != nullptr)
        {
            cout << p->v << ' ';
            p = p->next;
        }
        cout << endl;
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
        l.reverse();
        l.print();
    }

    return 0;
}