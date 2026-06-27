/*18. 第k小的元素
第k小的元素
一、问题描述
给定一棵二叉搜索树（BST），找出其中第k小的元素（1 ≤ k ≤ 节点总数）。

二、输入形式
第一行输入一个正整数k（1 ≤ k ≤ 10000）。
第二行输入若干个整数，表示BST的先序遍历序列，空节点用-1表示。

三、输出形式
输出一个整数，表示第k小的元素。

四、样例输入

3
5 3 2 -1 -1 4 -1 -1 6 -1 -1
五、样例输出

4
六、样例说明
BST结构：

    5
   / \
  3   6
 / \
2   4
中序遍历（升序）：2, 3, 4, 5, 6
第3小的元素是4。

七、评分标准
共8个测试用例。

八、类库使用要求
必须手动实现BST结构。*/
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
    int val;
    node(int v) : lc(nullptr), rc(nullptr), val(v) {}
};

node *build(vector<int> &v, int &i)
{
    if (i >= v.size())
        return nullptr;
    int k = v[i++];
    if (k== -1)
        return nullptr;
    node *p = new node(k);
    p->lc = build(v, i);
    p->rc = build(v, i);
    return p;
}

void pri(node *p, int &cnt, int k)
{
    if (p != nullptr)
    {
        pri(p->lc, cnt, k);
        cnt++;
        if (cnt == k)
        {
            cout << p->val << endl;
            return;
        }
        pri(p->rc, cnt, k);
    }
}
int main()
{
    int k, e;
    vector<int> v, w;
    string s;
    cin >> k;
    cin.ignore();
    getline(cin, s);
    stringstream ss(s);
    while (ss >> e)
    {
        v.push_back(e);
    }
    int index = 0;
    node *r = build(v, index);
    int cnt = 0;
    pri(r, cnt, k);
    return 0;
}