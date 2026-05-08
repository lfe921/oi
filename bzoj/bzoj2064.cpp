#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,nn,mm,a[15],b[15],suma[1025],sumb[1025];
int dp[1025][1025];
int main(){
	n=read(),nn=(1<<n);
	rep(i,0,n-1)a[i]=read(),suma[(1<<i)]=a[i];
	m=read(),mm=(1<<m);
	rep(i,0,m-1)b[i]=read(),sumb[(1<<i)]=b[i];
	rep(i,1,nn-1)suma[i]=suma[(i&(-i))]+suma[i^(i&(-i))];
	rep(i,1,mm-1)sumb[i]=sumb[(i&(-i))]+sumb[i^(i&(-i))];
	rep(i,1,nn-1)rep(j,1,mm-1){
		rep(k,0,n-1)if(i&(1<<k))//ÊÇ×Ó¼¯  
			dp[i][j]=max(dp[i][j],dp[i^(1<<k)][j]);
		rep(k,0,m-1)if(j&(1<<k))
			dp[i][j]=max(dp[i][j],dp[i][j^(1<<k)]);
		if(suma[i]==sumb[j])dp[i][j]++;
	}
	printf("%d\n", (n+m-2*dp[nn-1][mm-1]));
	return 0;
}
