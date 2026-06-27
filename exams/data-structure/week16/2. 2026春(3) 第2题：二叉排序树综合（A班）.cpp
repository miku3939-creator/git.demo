/*【问题描述】从标准输入读取若干整数（允许重复）、待删除整数x和待查找整数y；构建结点包含数据值与重复出现次数的二叉排序树。依次完成以下操作：按二叉树括号表示法输出原树；删除一个x后输出树的中序遍历序列；在该中序序列中对y执行二分查找，并输出查找比较次数（无论成功与否）。例如，依次输入12个元素50 35 70 50 40 55 65 50 20 80 20 40，所建立的二叉排序树如图

tu1.png

【实验要求】

（1）二叉排序树的构造方法可自行选择。

（2）中序遍历序列仅输出结点数据值，不输出重复次数。

（3）在二叉排序树中删除整数x：若x重复出现，则将其次数减1；若x仅出现一次，则直接删除对应结点。

【输入形式】从键盘输入三行数据：第一行为若干以空格分隔的整数（可重复），第二行、第三行分别输入待删除整数x与待二分查找的整数y。

【输出形式】按要求输出三行内容：

第一行输出初始二叉排序树的括号表示法，

第二行输出删除元素 x后的树的中序遍历序列，

第三行输出对y进行二分查找的比较次数。

【样例输入】


50 35 70 50 40 55 65 50 20 80 20 40
55
66

【样例输出】

50|3(35|1(20|2,40|2),70|1(55|1(,65|1),80|1))

20 35 40 50 65 70 80

3*/
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

struct node
{
    int val, cnt;
    node *lc, *rc;
    node(int v) : val(v), cnt(1), lc(nullptr), rc(nullptr) {}
};

node *insert(node *r, int x)
{
    if (!r)
        return new node(x);
    if (x < r->val)
        r->lc = insert(r->lc, x);
    else if (x > r->val)
        r->rc = insert(r->rc, x);
    else
        r->cnt++;
    return r;
}

node *findMin(node *r)
{
    while (r->lc)
        r = r->lc;
    return r;
}

node *remove(node *r, int x)
{
    if (!r)
        return nullptr;

    if (x < r->val)
    {
        r->lc = remove(r->lc, x);
    }
    else if (x > r->val)
    {
        r->rc = remove(r->rc, x);
    }
    else
    {
        if (r->cnt > 1)
        {
            r->cnt--;
            return r;
        }

        if (!r->lc)
        {
            node *t = r->rc;
            delete r;
            return t;
        }
        if (!r->rc)
        {
            node *t = r->lc;
            delete r;
            return t;
        }

        node *t = findMin(r->rc);
        r->val = t->val;
        r->cnt = t->cnt;
        r->rc = remove(r->rc, t->val);
    }
    return r;
}

void inorder(node *r, vector<int> &a)
{
    if (!r)
        return;
    inorder(r->lc, a);
    a.push_back(r->val);
    inorder(r->rc, a);
}

void printTree(node *r)
{
    if (!r)
        return;
    cout << r->val << "|" << r->cnt;
    if (r->lc || r->rc)
    {
        cout << "(";
        if (r->lc)
            printTree(r->lc);
        cout << ",";
        if (r->rc)
            printTree(r->rc);
        cout << ")";
    }
}

int binSearch(const vector<int> &a, int x)
{
    int l = 0, r = a.size() - 1, cnt = 0;
    while (l <= r)
    {
        int mid = (l + r) / 2;
        cnt++;
        if (a[mid] == x)
            return cnt;
        if (a[mid] < x)
            l = mid + 1;
        else
            r = mid - 1;
    }
    return cnt;
}

int main()
{
    node *root = nullptr;
    vector<int> input;
    string line;
    getline(cin, line);

    int num = 0;
    bool has = false;
    for (char c : line)
    {
        if (isdigit(c))
        {
            num = num * 10 + (c - '0');
            has = true;
        }
        else
        {
            if (has)
            {
                input.push_back(num);
                num = 0;
                has = false;
            }
        }
    }
    if (has)
        input.push_back(num);

    int x, y;
    cin >> x >> y;

    for (int v : input)
        root = insert(root, v);

    printTree(root);
    cout << endl;

    root = remove(root, x);

    vector<int> seq;
    inorder(root, seq);

    for (size_t i = 0; i < seq.size(); i++)
    {
        cout << seq[i];
        if (i + 1 < seq.size())
            cout << " ";
    }
    cout << endl;

    cout << binSearch(seq, y) << endl;

    return 0;
}