#include<cstdio>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cmath>
using namespace std;
int n,a[5001],b[5001],dp[5001],maxn,num,cnt;//dp记录当前点的最大值
int main() {
	scanf("%d", &n);
	for(int i=1; i<=n; i++)
		scanf("%d", &a[i]);
	for(int i=1; i<=n; i++) {
		dp[i]=1;
		for(int j=1; j<i; j++) {
			if(a[j]>a[i]) {
				dp[i]=max(dp[i],(dp[j]+1));
			}
		}
		maxn=max(dp[i],maxn);
	}
	for(int i=1; i<=n; i++) {
		b[i]=dp[i]==1;
		for(int j=1; j<i; j++) {
			if(a[i]==a[j]&&dp[i]==dp[j])b[j]=0;
			if(a[i]<a[j]&&dp[i]==dp[j]+1)b[i]+=b[j];
		}
	}
	for(int i=1; i<=n; i++) {
		if(dp[i]==maxn)num+=b[i];
	}
	printf("%d %d", maxn, num);
	return 0;
}
