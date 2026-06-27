#include <iostream>
#include <vector>
using namespace std;
template <typename T1, typename T2>
struct avlnode // AVL树结点类模板
{
    T1 key;           // 关键字k
    T2 data;          // 关键字对应的值d
    avlnode *lc, *rc; // 左右指针
    int ht            // 当前结点的子树高度

    avlnode(T1 k, T2 d) // 构造函数，新建结点均为叶子，高度为1
    {
        key = k;
        data = d;
        lchild = rchild = NULL;
        ht = 1; // 当前结点的子树高度
    }
};
template <typename T1, typename T2>
class avl
{
public:
    avlnode<T1, T2> *r;
    avl() : r(nullptr) {}

    ~avl()
    {
        del(r);
        r = nullptr;
    }

    void del(avlnode<T1, T2> *p)
    {
        if (p != nullptr)
        {
            del(p->lc);
            del(p->rc);
            delete (p);
        }
    }

    int geth(avlnode<T1, T2> *p)
    {
        if (p == nullptr)
            return 0;
        return p->h;
    }

    avlnode<T1, T2> *rrotate(avlnode<T1, T2> *a)
    {
        avlnode<T1, T2> *b = a->lc;
        a->lc = b->rc;
        b->rc = a;
        a->ht = max(geth(a->rc), geth(a->lc)) + 1;
        b->ht = max(geth(b->rc), geth(b->lc)) + 1;
        return b;
    }

    avlnode<T1, T2> *lrotate(avlnode<T1, T2> *a)
    {
        avlnode<T1, T2> *b = a->rc;
        a->rc = b->lc;
        b->lc = a;
        a->ht = max(geth(a->rc), geth(a->lc)) + 1;
        b->ht = max(geth(b->rc), geth(b->lc)) + 1;
        return b;
    }

    avlnode<T1, T2> *ll(avlnode<T1, T2> *a) // LL型调整
    {
        return rrotate(a);
    }

    avlnode<T1, T2> *rr(avlnode<T1, T2> *a) // RR型调整
    {
        return lrotate(a);
    }

    avlnode<T1, T2> *lr(avlnode<T1, T2> *a) // LR型调整
    {
        avlnode<T1, T2> *b = a->lc; // 右式
        a->lc = lrotate(b);         // bL
        return rrotate(a);          // aR
    }

    avlnode<T1, T2> *rl(avlnode<T1, T2> *a) // RL型调整
    {
        avlnode<T1, T2> *b = a->rc; // 左式
        a->rc = rrotate(b);         // bR
        return lrotate(a);          // aL
    }

    avlnode<T1, T2> insert(avlnode<T1, T2> *p, T1 k, T2 d)
    {
        if (p == nullptr)
        {
            avlnode<T1, T2> *q = new avlnode<T1, T2>(k, d);
        }
        else if (k == p->key)
        {
            p->data = d;
            return p;
        }
        else if (k < p->key)
        {
            p->lc = insert(p->lc, k, d);
            if (geth(p->lc) - geth(p->rc) > 1)
            {
                if (k < p->lc->key)
                    p = ll(p);
                else
                    p = lr(p);
            }
        }
        else if (k > p->key)
        {
            p->lc = insert(p->lc, k, d);
            if (geth(p->rc) - geth(p->lc) > 1)
            {
                if (k > p->rc->key)
                    p = rr(p);
                else
                    p = rl(p);
            }
        }
        p->h = max(geth(p->lc), geth(p->rc)) + 1;
        return p;
    }

    avlnode<T1, T2> remove(avlnode<T1, T2> *p, T1 k)
    {
        if (p == nullptr)
            return p;
        else if (p->key == k)
        {
            if (p->lc == nullptr)
                return p->rc;
            else if (p->rc == nullptr)
                return p->lc;
            else
            {
                if (geth(p->lc) > geth(p->rc))
                {
                    avlnode<T1, T2> *q = p->lc;
                    while (q->rc != nullptr)
                    {
                        q = q->rc;
                    }
                    p = remove(p, q->key);
                    p->key = q->key;
                    p->data = q->data;
                    return p;
                }
                else
                {
                    avlnode<T1, T2> *q = p->rc;
                    while (q->lc != nullptr)
                    {
                        q = q->lc;
                    }
                    p = remove(p, q->key);
                    p->key = q->key;
                    p->data = q->data;
                    return p;
                }
            }
        }
        else if (k < p->key) // k<p->key的情况
        {
            p->lchild = remove(p->lchild, k);           // 在左子树中删除关键字k的结点
            if (geth(p->rchild) - geth(p->lchild) >= 2) // 找到失衡结点p
            {
                if (geth(p->rchild->lchild) > geth(p->rchild->rchild))
                    // print("以%d做RL调整" %(p->key))
                    p = rl(p); // 若结点p的右孩子的左子树较高,做RL型调整
                else
                    // print("以%d做RR型调整" %(p->key))
                    p = rr(p); // 若结点p的右孩子的右子树较高,做RR型调整
            }
        }
        else if (k > p->key) // k>p->key的情况
        {
            p->rchild = remove(p->rchild, k);           // 在右子树中删除关键字k的结点
            if (geth(p->lchild) - geth(p->rchild) >= 2) // 找到失衡结点p
            {
                if (geth(p->lchild->rchild) > geth(p->lchild->lchild))
                    // print("以%d做LR型调整" %(p->key))
                    p = lr(p); // 若结点p的左孩子的右子树较高,做LR型调整
                else
                    // print("以%d做LL型调整" %(p->key))
                    p = ll(p); // 若结点p的左孩子的左子树较高,做LL型调整
            }
        }
    }

    avlnode<T1, T2> *search(avlnode<T1, T2> *p, T1 k)
    {
        if (p == NULL)
            return NULL; // 空树返回Nonel
        if (p->key == k)
            return p->data; // 找到后返回p->data
        if (k < p->key)
            return search(p->lchild, k); // 在左子树中递归查找
        else
            return search(p->rchild, k); // 在右子树中递归查找
    }
};
