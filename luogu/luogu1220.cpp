#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#define maxn 60
using namespace std;
int a[maxn],sum[maxn],n,m,c;
int dp[maxn][maxn][2];
void read(int &x) {
	int f=1;x=0;char s=getchar();
	while(s<'0'||s>'9') {if(s=='-')f=-1;s=getchar();}
	while(s>='0'&&s<='9') {x=x*10+s-'0';s=getchar();}
	x*=f;
}
int main() {
	read(n);read(c);
	memset(dp,127,sizeof(dp));
	for(int i=1; i<=n; i++){
		read(a[i]);read(sum[i]);
		sum[i]+=sum[i-1];//预处理，以后O（1）查询区间，就不用O（n）了 
	}
	dp[c][c][0]=dp[c][c][1]=0;//初始化 
	for(int k=2; k<=n; k++){//length
		for(int i=1; i+k-1<=n; i++) {
			int j=i+k-1;
			dp[i][j][0]=min(dp[i+1][j][0]+(a[i+1]-a[i])*(sum[i]+sum[n]-sum[j]),dp[i+1][j][1]+(a[j]-a[i])*(sum[i]+sum[n]-sum[j]));
			dp[i][j][1]=min(dp[i][j-1][0]+(a[j]-a[i])*(sum[i-1]+sum[n]-sum[j-1]),dp[i][j-1][1]+(a[j]-a[j-1])*(sum[i-1]+sum[n]-sum[j-1]));
		}
	}
	int ans=min(dp[1][n][0],dp[1][n][1]);
	printf("%d\n", ans);
	return 0;
}
