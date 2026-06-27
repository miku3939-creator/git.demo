/*【问题描述】

使用输入构建一个二叉树，判断它是否是高度平衡的二叉树。本题中，一棵高度平衡二叉树定义为：一个二叉树每个节点的左右两个子树的高度差的绝对值不超过 1 。

【输入形式】

一行字符串，以完全二叉树的形式表示二叉树，节点用空格分开

【输出形式】

是平衡二叉树输出”True”，否则输出”False”

【样例输入一】

balance_1.jpg

3 9 20 null null 15 7

【样例输出一】

True

【样例输入二】

balance_2 (1).jpg

1 2 2 3 3 null null 4 4

【样例输出二】

False

【样例说明】

测试数据的文件名为in.txt，输出文件名为out.txt

【评分标准】

该题目有10个测试用例，每通过一个测试用例得10分*/
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

struct node
{
    string v;
    node *lc;
    node *rc;
    node(string v) : v(v), lc(nullptr), rc(nullptr) {}
};
int height(node *r)
{
    if (r == nullptr)
        return 0;
    int lh = height(r->lc);
    int rh = height(r->rc);
    if (lh == -1 || rh == -1)
        return -1;
    if (lh - rh > 1 || rh - lh > 1)
        return -1;
    return max(lh, rh)+1;
}

int main()
{
    ifstream in("in.txt");
    ofstream out("out.txt");
    vector<node *> v;
    string s, e;
    getline(in, s);
    stringstream ss(s);
    while (ss >> e)
    {
        if (e != "null")
            v.push_back(new node(e));
        else
            v.push_back(nullptr);
    }
    int n = v.size();
    node *r = v[0];
    for (int i = 0; i < n; i++)
    {
        if (v[i] == nullptr)
            continue;

        int l = i * 2 + 1;
        int r = i * 2 + 2;

        if (l < n)
            v[i]->lc = v[l];
        if (r < n)
            v[i]->rc = v[r];
    }
    if (height(r) == -1)
        out << "False" << endl;
    else
        out << "True" << endl;
    return 0;
}