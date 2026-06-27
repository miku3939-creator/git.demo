/*1. 判断二叉树是否对称
一、问题描述
给定一棵二叉树，检查它是否是轴对称的（镜像对称）。

二、输入形式
一行若干个整数，表示二叉树的先序遍历序列，空节点用-1表示。

三、输出形式
输出"YES"表示对称，输出"NO"表示不对称。

四、样例输入

1 2 3 -1 -1 4 -1 -1 2 4 -1 -1 3 -1 -1
五、样例输出

YES
六、样例说明
对称二叉树：

    1
   / \
  2   2
 / \ / \
3  4 4  3
以根节点为轴，左右子树镜像对称。

七、评分标准
共8个测试用例。

八、类库使用要求
必须手动实现二叉树结构。*/
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;
class node
{
public:
    node *lc;
    node *rc;
    int data;
    node() : lc(NULL), rc(NULL) {}
    node(int d) : lc(NULL), rc(NULL), data(d) {}
};
class tree
{
public:
    node *r;
    tree() : r(NULL) {}
    ~tree()
    {
        del(r);
        r = NULL;
    }
    void del(node *p)
    {
        if (p != NULL)
        {
            del(p->lc);
            del(p->rc);
            delete p;
        }
    }
    node *build(vector<int> &v, int &index)
    {
        if (index >= v.size())
            return nullptr;
        int val = v[index++];
        if (val == -1)
            return nullptr;
        node *p = new node(val);
        p->lc = build(v, index);
        p->rc = build(v, index);
        return p;
    }
    bool twins(node *p, node *q)
    {
        if (p == nullptr && q == nullptr)
            return true;
        if (p == nullptr || q == nullptr)
            return false;
        return (p->data == q->data) && twins(p->rc, q->lc) && twins(p->lc, q->rc);
    }
    bool twin()
    {
        if (r == nullptr)
            return true;
        return twins(r->lc, r->rc);
    }
};
int main()
{
    string line;
    int e, index = 0;
    vector<int> v;
    getline(cin, line);
    stringstream ss(line);
    while (ss >> e)
    {
        v.push_back(e);
    }
    tree t;
    t.r = t.build(v, index);
    if (t.twin())
        cout << "YES" << endl;
    else
        cout << "NO" << endl;
    return 0;
}