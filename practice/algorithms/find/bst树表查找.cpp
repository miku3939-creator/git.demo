#include <iostream>
#include <vector>
using namespace std;
template <typename T1, typename T2>
struct bstnode
{
    T1 key;  // 存放关键字,假设关键字为T1类型
    T2 data; // 存放数据项,假设数据项为T2类型
    bstnode *lc;
    bstnode *rc;
    BSTNode(T1 k, T2 d) // 构造方法
    {
        key = k;
        data = d;
        lchild = rchild = NULL;
    }
};
template <typename T1, typename T2>
class bst
{
public:
    bstnode<T1, T2> *r;
    bstnode<T1, T2> *f; // 用于存放待删除结点的双亲结点
    bst()
    {
        r = nullptr;
        f = nullptr;
    }
    ~bst()
    {
        del(r);
        r = nullptr;
    }
    voif del(bstnode<T1, T2> *p)
    {
        if (p != nullptr)
        {
            del(p->lc);
            del(p->rc);
            delete (p);
        }
    }

    bstnode<T1, T2> *insert(bstnode<T1, T2> *p, T1 k, T2 d) // 在以p为根的BST中插入关键字为k的结点
    {
        if (p == nullptr)
            p = new bstnode<T1, T2>(k, d);
        else if (k < p->key)
            p->lc = insert(p->lc, k, d);
        else if (k > p->key)
            p->rc = insert(p->rc, k, d);
        else
            p->data = d;
        return p;
    }

    void creaet(vector<T1> &a, vector<T2> &b) // 由a和b向量创建一棵BST
    {
        r = new BSTNode<T1, T2>(a[0], b[0]); // 创建根结点
        for (int i = 1; i < a.size(); i++)   // 创建其他结点
            insert(r, a[i], b[i]);           // 插入(a[i],b[i])
    }

    bstnode<T1, T2> *findk(bstnode<T1, T2> *p, T1 k)
    {
        if (p == nullptr)
            return nullptr;
        if (p->key == k)
            return p;
        if (k < p->key)
            return findk(p->lc, k);
        else
            return findk(p->rc, k);
    }

    bool dek(BSTNode<T1, T2> *p, T1 k, int flag)
    {
        if (p == NULL)
            return false; // 空树返回False
        if (p->key == k)
            return dekn(p, f, flag); // 找到后删除p结点
        if (k < p->key)
        {
            f = p;
            return dek(p->lchild, k, 0); // 在左子树中递归查找
        }
        else
        {
            f = p;
            return dek(p->rchild, k, 1); // 在右子树中递归查找
        }
    }

    bool dekn(BSTNode<T1,T2> *p,BSTNode<T1,T2> *f,int flag)
}
