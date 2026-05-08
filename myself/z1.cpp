/*锁
【题目描述】
给出 N 和 K，要求生成从 0 到 2^N-1 的一个序列，序列的第一项为 0，并且该序 列满足以下三个条件： （1）序列长度为 2^N，保证 0 到 2^N-1 每个数都用了且只用了一次。 （2）序列中任意两相邻的数都是由前一个数在其二进制下，改变了具有相同值 的若干位而形成的，即把其中若干个 0 变为 1，或把其中若干个 1 变成 0，并且 只能 2 选 1. （3）当存在多个序列满足前两个条件的时候，要保证字典序最小，即由前一个 数生成后一个数的时候，要挑值最小的数（当然是满足前两个条件的情况下）。 现在问你这个序列前 K 项中的最大值是多少，输出其二进制形式，注意一定要 输出 N 位，包括前导零。
【输入文件】
仅一行，两个整数 N，K。
【输出文件】
一个二进制的数，为所求的答案。
【样例输入】
3 8
【样例输出】
111
【样例解释】
整个序列为“000”，“001”，“011”，“010”，“110”，“100”，“101”，“111”。
【数据规模】
1<=N<=50,1<=K<=2^N，注意 K 可能超过 longint。
题解
玄学比较，玄学混分，大概就是找规律吧，多写几个，写到20左右一般就能看出规律了，然后就xjb乱搞，还没弄懂证明就A了*/
#include <iostream>
#include <cstdio>
#include <cstring>
#define LL long long
using namespace std;
LL K,n;
LL l,r;
LL dfs(int p,LL k){
    if(p<0)return 0;
    LL half=(1l<<p);
    if(k<=half)return dfs(p-1,k);
    else if(k==half+1)return dfs(p-1,half)+half;
    else return dfs(p-1,k-half-1)+half;
}
LL Max(int p,LL k){
    if(p<0)return 0;
    LL half=(1ll<<p);
    if(k<=half)return Max(p-1,k);
    LL now=dfs(p,half+1);
    if(k==half+1)return now;
    else return max(now,Max(p,k-half-1)+half);
}
int main(){
    scanf("%d%lld",&n,&K);
    LL ans=Max(n-1,K);
    for(int i=n-1;i>=0;i--)
        cout<<(((1ll<<i)&ans)?"1":"0");
}
