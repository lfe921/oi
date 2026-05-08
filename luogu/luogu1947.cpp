#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define readh scanf("\n")
#define gc(A,B) a[A][B]=getchar()
using namespace std;
int n,m,t,sum[60][60];	  char a[60][60];
int dp[60][60][60],f[60][3000],g[60][60];
int main(){
	scanf("%d%d%d", &n, &m, &t);
	rep(i,1,n){ readh; rep(j,1,m)	 {
		gc(i,j);sum[i][j]=sum[i][j-1];
		if(a[i][j]=='0')sum[i][j]++;}}
	rep(i,1,n)rep(j,1,m)rep(p,1,m)rep(q,0,j-1)        {
		int t1=sum[i][j]-sum[i][q] , t2=max(t1,j-q-t1);
		dp[i][j][p]=max(dp[i][j][p],dp[i][q][p-1]+t2);}
	rep(i,1,n)rep(j,1,m)rep(k,1,m)
		g[i][j]=max(g[i][j],dp[i][k][j]);
	rep(i,1,n)rep(j,1,t)rep(k,0,j) 
		f[i][j]=max(f[i][j],f[i-1][j-k]+g[i][k]);
	printf("%d\n", f[n][t]);	return 0;
}
