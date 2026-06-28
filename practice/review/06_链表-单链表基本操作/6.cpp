#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct node
{
    int v;
    node *next;
    node() : next(nullptr) {}
    node(int v) : v(v), next(nullptr) {}
};

struct list
{
    node *head;
    node *rear;
    list() : head(nullptr), rear(nullptr) {}

    void insert0(int v)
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

    void insert(int pos, int v)
    {
        if (pos == 0)
        {
            node *p = new node(v);
            p->next = head;
            head = p;
        }
        else
        {
            node *p = head;
            pos -= 1;
            while (pos > 0)
            {
                p = p->next;
                pos--;
            }
            node *q = p->next;
            p->next = new node(v);
            p->next->next = q;
        }
        cout << "OK" << endl;
    }

    void del(int pos)
    {
        if (pos == 0)
        {
            node *p = head;
            cout<<p->v<<endl;
            head = p->next;
            delete (p);
        }
        else
        {
            node *p = head;
            pos -= 1;
            while (pos > 0)
            {
                p = p->next;
                pos--;
            }
            cout << p->next->v << endl;
            node *q = p->next;
            p->next = q->next;
            delete (q);
        }
    }

    void sea(int v)
    {
        node *p = head;
        int i = 0;
        while (p != nullptr)
        {
            if (p->v == v)
            {
                cout << i << endl;
                return;
            }
            p = p->next;
            i++;
        }
        cout << -1 << endl;
    }

    void print()
    {
        node *p = head;
        while (p != nullptr)
        {
            cout << p->v<<' ';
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
            string op;
            int v, pos;
            list l;
        for (int i = 0; i < n; i++)
        {
    
            cin >> op;

            if (op == "CREATE")
            {
                string s;
                getline(cin, s);
                stringstream ss(s);
                while (ss >> v)
                {
                    l.insert0(v);
                }
            }
            else if (op == "INSERT")
            {
                cin >> pos >> v;
                l.insert(pos, v);
            }
            else if (op == "DELETE")
            {
                cin >> pos;
                l.del(pos);
            }
            else if (op == "SEARCH")
            {
                cin >> v;
                l.sea(v);
            }
            else if (op == "PRINT")
            {
                l.print();
            }
        }
    }

    return 0;
}