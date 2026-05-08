#include<bits/stdc++.h>
#define mod 123456789
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[10005];
int c[10005],dp[10005][105],ans;
void ad(int &x,int y){(x+=y)%=123456789;}
void add(int &x,int y){x+=y;x>mod?x-=mod:0;}
void mdf(int x,int v){for(;x<=n;x+=(x&(-x)))ad(c[x],v);}
int ask(int x){int r=0;for(;x;x-=(x&-x))ad(r,c[x]);return r;}
int lsh[10005],lxs;
int main(){
//	freopen("test.in","r",stdin);
	for(;scanf("%d%d", &n, &m)!=EOF;lxs=0){
		for(int i=1;i<=n;i++)
			a[i]=read(),lsh[++lxs]=a[i];
		sort(lsh+1,lsh+1+lxs);
		lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
		for(int i=1;i<=n;i++)
			a[i]=lower_bound(lsh+1,lsh+1+lxs,a[i])-lsh;
		memset(dp,0,sizeof(dp));
		for(int i=1;i<=n;i++)dp[i][1]=1;
		for(int j=2;j<=m;j++){
			memset(c,0,sizeof(c));
			for(int i=1;i<=n;i++){
				dp[i][j]=ask(a[i]-1);
				mdf(a[i],dp[i][j-1]);
			}
		}
		ans=0;
		for(int i=1;i<=n;i++)add(ans,dp[i][m]);
		printf("%d\n", ans);
	}
	return 0;
}
