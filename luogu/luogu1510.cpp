#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstring>
#define maxn 10005
using namespace std;
int v,n,c;// 需要V ， 有N个 ， 剩余体力C
int k[maxn],m[maxn],dp[maxn];// 体积K，消耗体力M
int main() {
	scanf("%d%d%d", &v, &n, &c);
	int yjq=-1;
	for(int i=1; i<=n; i++) {
		scanf("%d%d", &k[i], &m[i]);
	}
	for(int i=1; i<=n; i++) {
		for(int j=c; j>=m[i]; j--) {
			dp[j]=max(dp[j],dp[j-m[i]]+k[i]);
			if(dp[j]>=v)yjq=max(yjq,c-j);
		}
	}
	if(yjq!=-1)printf("%d", yjq);
	else cout<<"Impossible"<<endl;
	return 0;
}
