#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n[35],m,dp[155];
char s[155],t[35][25];
bool f[155][155],g[155][155][35][25];
//f[l][r]表示 [l,r]是否可以全部删掉. 
//g[l][r][i][j]表示 [l,r]是否能够删成第 i个字符串的前 j个字符. 
int main() {
	scanf("%s", s+1),m=read(),n[0]=strlen(s+1);
	for(int i=1;i<=m;i++)
		scanf("%s", t[i]+1),n[i]=strlen(t[i]+1);
	for(int i=1;i<=n[0];i++){
		f[i][i-1]=1;
		for(int j=1;j<=m;j++)g[i][i-1][j][0]=1;
	}
	for(int L=1;L<=n[0];L++)for(int l=1,r;l<=n[0]-L+1;l++){
		r=l+L-1;
		for(int i=1;i<=m;i++){
			for(int j=1;j<=n[i];j++)
				if(s[r]==t[i][j])g[l][r][i][j]|=g[l][r-1][i][j-1];
			for(int j=0;j<=n[i];j++)for(int p=l;p<=r;p++)
				g[l][r][i][j]|=(g[l][p-1][i][j]&f[p][r]);
		}
		for(int i=1;i<=m;i++)f[l][r]|=g[l][r][i][n[i]];
	}
	for(int i=1;i<=n[0];i++){
		dp[i]=dp[i-1]+1;
		for(int j=1;j<=i;j++)
			if(f[j][i])dp[i]=min(dp[i],dp[j-1]);
	}
	printf("%d\n", dp[n[0]]);
	return 0;
}
