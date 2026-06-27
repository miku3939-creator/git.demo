/*最小编辑距离
一、问题描述
给定两个字符串word1和word2，计算出将word1转换成word2所使用的最少操作数。

可以进行的操作有：

插入一个字符

删除一个字符

替换一个字符

二、输入形式
两行输入，第一行是word1，第二行是word2。字符串长度不超过1000。

三、输出形式
输出一个整数，表示最小编辑距离。

四、样例输入

horse
ros
五、样例输出

3
六、样例说明
horse → rorse（将'h'替换为'r'）
rorse → rose（删除'r'）
rose → ros（删除'e'）

共3步。

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用string、vector。使用动态规划。*/
#include<iostream>
#include<string>
#include<vector>
using namespace std;
int main(){
    string a,b;
    cin>>a>>b;
    int m=a.size(),n=b.size();
    vector<vector<int>> dp(m+1,vector<int> (n+1,0));
    for(int i=0;i<=m;i++)dp[i][0]=i;
    for(int i=0;i<=n;i++)dp[0][i]=i;

    for(int i=1;i<=m;i++)
    for(int j=1;j<=n;j++){
        if(a[i-1]==b[j-1]){
            dp[i][j]=dp[i-1][j-1];
        }
        else{
            dp[i][j]=min(min(dp[i-1][j]+1,dp[i][j-1]+1),dp[i-1][j-1]+1);
        }
    }
    cout<<dp[m][n]<<endl;
    return 0;
}