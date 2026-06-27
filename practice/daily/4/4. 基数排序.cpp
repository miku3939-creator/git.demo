/*4. 基数排序
一、问题描述
给定一个非负整数数组，使用基数排序算法将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素（0 ≤ 元素 ≤ 10^9）。

三、输出形式
输出排序后的数组，元素用空格分隔。

四、样例输入

8
170 45 75 90 802 24 2 66
五、样例输出

2 24 45 66 75 90 170 802
六、评分标准
共10个测试用例。

七、类库使用要求
可以使用vector、queue。*/

#include <iostream>
#define maxv 20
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
};

int getd(int v){
    int k=0;
    while(v>0){
        v=v/10;
        k++;
    }
    return k;
}
int geti(int v, int i)
{
    int k = 0;
    for (int j = 0; j <= i; j++)
    {
        k = v % 10;
        v = v / 10;
    }
    return k;
}
void radixsort(list &l, int d)
{
    node *front[maxv];
    node *rear[maxv];
    node *p, *q;
    for (int i = 0; i < d; i++)
    {
        for (int j = 0; j < 10; j++)

            front[j] = rear[j] = nullptr;
        p = l.head;
        while (p != nullptr)
        {
            int k = geti(p->val, i);
            if (front[k] == nullptr)
            {
                front[k] = p;
                rear[k] = p;
            }
            else
            {
                rear[k]->next = p;
                rear[k] = p;
            }
            p = p->next;
        }
        node *n = nullptr;
        for (int j = 0; j < 10; j++)
        {
            if (front[j] != nullptr)
            {
                if (n == nullptr)
                {
                    n = front[j];
                    q = rear[j];
                }
                else
                {
                    q->next = front[j];
                    q = rear[j];
                }
            }
        }
        q->next = nullptr;
        l.head= n;
    }
}
int main()
{
    int n,e;
    list l;
    int d=0;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>e;
        l.insert(e);
        int di=getd(e);
        if(di>d)d=di;
    }
    radixsort(l,d);
    node *p=l.head;
    while(p!=nullptr){
        cout<<p->val<<' ';
        p=p->next;
    }
    return 0;
}