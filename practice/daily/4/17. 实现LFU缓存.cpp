/*17. 实现LFU缓存
实现LFU缓存
一、问题描述
设计和实现一个LFU（最不经常使用）缓存机制。

要求：

当缓存满时，淘汰访问次数最少的key；访问次数相同时，淘汰最久未使用的

支持get和put操作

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

PUT 1 1：缓存{1=1}，访问次数1:1次

PUT 2 2：缓存{1=1, 2=2}，访问次数1:各1次

GET 1：返回1，访问次数1:2次，2:1次

PUT 3 3：容量满，2访问次数最少，淘汰2，缓存{1=1, 3=3}

GET 2：2不存在，返回-1

GET 3：返回3

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用unordered_map、list、set。*/
#include <iostream>
#include <unordered_map>
#include <list>
using namespace std;

class LFUCache {
private:
    int cap, minFreq;

    struct Node {
        int val, freq;
    };

    unordered_map<int, Node> keyToValFreq;
    unordered_map<int, list<int>> freqToKeys;
    unordered_map<int, list<int>::iterator> keyToIter;

public:
    LFUCache(int capacity) {
        cap = capacity;
        minFreq = 0;
    }

    void touch(int key) {
        int freq = keyToValFreq[key].freq;

        // 从旧freq链表删除
        freqToKeys[freq].erase(keyToIter[key]);

        // freq++
        keyToValFreq[key].freq++;

        int newFreq = freq + 1;
        freqToKeys[newFreq].push_front(key);
        keyToIter[key] = freqToKeys[newFreq].begin();

        // 如果旧freq空了，更新minFreq
        if (freqToKeys[freq].empty() && freq == minFreq) {
            minFreq++;
        }
    }

    int get(int key) {
        if (!keyToValFreq.count(key)) return -1;
        touch(key);
        return keyToValFreq[key].val;
    }

    void put(int key, int value) {
        if (cap == 0) return;

        if (keyToValFreq.count(key)) {
            keyToValFreq[key].val = value;
            touch(key);
            return;
        }

        if (keyToValFreq.size() == cap) {
            // 删除 minFreq 中最久未使用的
            int delKey = freqToKeys[minFreq].back();

            freqToKeys[minFreq].pop_back();
            keyToValFreq.erase(delKey);
            keyToIter.erase(delKey);
        }

        keyToValFreq[key] = {value, 1};
        freqToKeys[1].push_front(key);
        keyToIter[key] = freqToKeys[1].begin();
        minFreq = 1;
    }
};