/*排序链表
一、问题描述
给定一个单链表的头节点，使用归并排序算法对链表进行升序排序，返回排序后的链表头节点。

二、输入形式
一行若干个整数，表示链表节点值，以-1结束。

三、输出形式
输出排序后的链表节点值，用空格分隔。

四、样例输入

4 2 1 3 -1
五、样例输出

1 2 3 4
六、评分标准
共10个测试用例。

七、类库使用要求
必须手动实现链表结构和归并排序。
*/
#include <iostream>
using namespace std;
struct node
{
    int val;
    node *next;

    node() : next(nullptr) {}
    node(int v) : val(v), next(nullptr) {}
};
struct list
{
    node *head;
    node *tail;
    list() : head(nullptr), tail(nullptr) {}
    void insert(int v)
    {
        if (head == nullptr)
        {
            head = new node(v);
            tail = head;
        }
        else
        {
            tail->next = new node(v);
            tail = tail->next;
        }
    }
    void print()
    {
        node *p = head;
        while (p != nullptr)
        {
            cout << p->val << ' ';
            p = p->next;
        }
        cout << endl;
    }
};
node *findm(node *r)
{
    if (r == nullptr || r->next == nullptr)
        return r;
    node *p = r, *q = r;
    while (q->next != nullptr && q->next->next != nullptr)
    {
        p = p->next;
        q = q->next->next;
    }
    return p;
}
node *merge(node *l, node *r)
{
    if (l == nullptr)
        return r;
    if (r == nullptr)
        return l;
    node dummy;
    node *p = &dummy;
    while (l != nullptr && r != nullptr)
    {
        if (l->val < r->val)
        {
            p->next = l;
            p = p->next;
            l = l->next;
        }
        else
        {
            p->next = r;
            p = p->next;
            r = r->next;
        }
    }
    if(l != nullptr)
    {
        p->next = l;
    }
    if (r != nullptr)
    {
        p->next = r;
    }
    return dummy.next;
}
node *mergesort(node *h)
{
    if (h == nullptr || h->next == nullptr)
        return h;
    node *m = findm(h);
    node *r = m->next;
    m->next = nullptr;
    h = mergesort(h);
    r = mergesort(r);
    h = merge(h, r);
    return h;
}

int main()
{
    list l;
    int n = 0;
    while (n != -1)
    {
        cin >> n;
        if (n != -1)
            l.insert(n);
    }
    l.head=mergesort(l.head);
    l.print();
    return 0;
}