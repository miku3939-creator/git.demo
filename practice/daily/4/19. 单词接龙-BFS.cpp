/*19. 单词接龙-BFS
单词接龙-BFS
一、问题描述
给定两个单词beginWord和endWord，以及一个字典wordList，找到从beginWord到endWord的最短转换序列的长度。

转换规则：

每次只能改变一个字母

转换过程中的中间单词必须在字典中

所有单词长度相同

二、输入形式
第一行输入beginWord。
第二行输入endWord。
第三行输入一个整数n，表示字典中单词数量。
接下来n行，每行一个单词，表示字典。

三、输出形式
输出最短转换序列的长度（包括beginWord和endWord）。如果不存在，输出0。

四、样例输入

hit
cog
6
hot
dot
dog
lot
log
cog
五、样例输出

5
六、样例说明
一个最短转换序列：hit → hot → dot → dog → cog
长度为5。

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用string、vector、queue、unordered_set。*/
#include <iostream>
#include <unordered_set>
#include <queue>
#include <string>
using namespace std;
int bfs(string b, string e, unordered_set<string> &a)
{
    queue<pair<string, int>> q;
    q.push({b, 1});
    while (!q.empty())
    {

        string u = q.front().first;
        int step = q.front().second;
        q.pop();

        if (u == e)
            return step;
        int n = b.size();
        for (int i = 0; i < n; i++)
        {
            string v=u;
            for (char j = 'a'; j <= 'z'; j++)
            {
                v[i] = j;
                if (a.count(v))
                {
                    q.push({v, step + 1});
                    a.erase(v);
                }
            }
        }
    }
    return 0;
}

int main()
{
    string b, e;
    unordered_set<string> a;
    int n;
    cin >> b >> e;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        string s;
        cin >> s;
        a.insert(s);
    }
    if (!a.count(e))
    {
        cout << 0 << endl;
        return 0;
    }
    cout << bfs(b, e, a) << endl;
    return 0;
}