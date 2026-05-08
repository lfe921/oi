#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define mod 1024523
using namespace std;
inline int read() {
	int x=0,f=1;
	char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
void write(int x) {
	if(x>10)write(x/10);
	putchar(x%10+'0');
}
void print(int x) {write(x);puts("");}
char a[505],b[505];
int zt=0,n,m,dp[2][505][505];//¹ö¶¯
int main() {
	n=read(),m=read();
	scanf("%s", a+1);
	scanf("%s", b+1);
	dp[0][0][0]=1;
	rep(i,0,n) {
		rep(j,0,m)rep(k,0,n) {
			int p=i+j-k;
			if(p<=m&&p>=0) {
				if(a[i+1]==a[k+1]) (dp[zt^1][j][k+1]+=dp[zt][j][k])%=mod;
				if(a[i+1]==b[p+1]) (dp[zt^1][j][k] += dp[zt][j][k])%=mod;
				if(b[j+1]==a[k+1]) (dp[zt][j+1][k+1]+=dp[zt][j][k])%=mod;
				if(b[j+1]==b[p+1]) (dp[zt][j+1][k] += dp[zt][j][k])%=mod;
				dp[zt][j][k]=0;
			}
		}zt^=1;
	}
	print(dp[zt][m][n]);
	return 0;
}
