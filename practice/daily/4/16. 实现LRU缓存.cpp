/*
16. 实现LRU缓存
实现LRU缓存
一、问题描述
设计和实现一个LRU（最近最少使用）缓存机制。

要求：

使用哈希表+双向链表实现

支持get和put操作

get：获取key对应的value，如果不存在返回-1

put：插入或更新key-value，如果容量满则淘汰最久未使用的

二、输入形式
第一行输入一个正整数capacity（1 ≤ capacity ≤ 1000），表示缓存容量。
第二行输入一个正整数m（1 ≤ m ≤ 10000），表示操作数量。
接下来m行，每行一个操作：

GET key：获取key的值

PUT key value：插入或更新key-value

三、输出形式
对于每个GET操作，输出对应的值或-1。

四、样例输入

2
6
PUT 1 1
PUT 2 2
GET 1
PUT 3 3
GET 2
GET 3
五、样例输出

1
-1
3
六、样例说明
操作过程：

PUT 1 1：缓存{1=1}

PUT 2 2：缓存{1=1, 2=2}

GET 1：返回1，1变为最近使用

PUT 3 3：容量满，淘汰2，缓存{1=1, 3=3}

GET 2：2不存在，返回-1

GET 3：返回3

七、评分标准
共10个测试用例。

八、类库使用要求
必须使用哈希表+双向链表实现。可以使用unordered_map和手动实现双向链表。*/
#include <iostream>
#include <unordered_map>
using namespace std;

struct Node {
    int key, val;
    Node *prev, *next;
    Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int cap;
    unordered_map<int, Node*> mp;
    Node *head, *tail;

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int capacity) {
        cap = capacity;
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) return -1;

        Node* node = mp[key];
        remove(node);
        insertFront(node);
        return node->val;
    }

    void put(int key, int value) {
        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];
            node->val = value;
            remove(node);
            insertFront(node);
        } else {
            if (mp.size() == cap) {
                Node* del = tail->prev;
                mp.erase(del->key);
                remove(del);
                delete del;
            }

            Node* node = new Node(key, value);
            mp[key] = node;
            insertFront(node);
        }
    }
};

int main() {
    int capacity, m;
    cin >> capacity >> m;

    LRUCache cache(capacity);

    string op;
    while (m--) {
        cin >> op;
        if (op == "GET") {
            int key;
            cin >> key;
            cout << cache.get(key) << endl;
        } else {
            int key, value;
            cin >> key >> value;
            cache.put(key, value);
        }
    }

    return 0;
}