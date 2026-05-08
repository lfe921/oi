#include<bits/stdc++.h>
#define mod 998244353
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void add_(int &x,const int &y){x+=y;x=x<mod?x:x-mod;}
inline int del(int x,const int &y){x-=y;return x<0?x+mod:x;}
int K,ans,fac[80],inv[80];
struct Graph{
	int n,head[4005],eot;
	struct edge{
		int t,nxt;
	}e[8005];
	#define to e[i].t
	void add(int u,int v){
		e[++eot]=(edge){v,head[u]};head[u]=eot;
		e[++eot]=(edge){u,head[v]};head[v]=eot;
	}
	int f[4005][80],g[4005][80];
	void dfs(int x,int pa){
		for(int i=head[x];i;i=e[i].nxt){
			if(to==pa)continue;dfs(to,x);
			for(int j=0;j<=K;j++)add_(f[x][j],g[to][j]);
		}
		g[x][0]=1;for(int i=1;i<=K;i++)for(int j=0;j<i;j++)
			add_(g[x][i],(int)(1LL*g[x][j]*f[x][i-j-1]%mod));
	}
	int dp[4005][80],cnt[80];
	void Dfs(int x,int pa){
		for(int i=head[x];i;i=e[i].nxt){
			if(to==pa)continue;
			for(int j=0;j<=K;j++)g[x][j]=0;g[x][0]=1;
			for(int p=1;p<=K;p++)for(int q=0;q<p;q++)
				add_(g[x][p],(int)(1LL*del(f[x][q],g[to][q])*g[x][p-q-1]%mod));
			for(int j=0;j<=K;j++)add_(f[to][j],g[x][j]);
			dp[to][0]=1;for(int p=1;p<=K;p++)for(int q=0;q<p;q++)
				add_(dp[to][p],(int)(1LL*f[to][q]*dp[to][p-q-1]%mod));
			Dfs(to,x);
		}
	}
	void buildGraph(){
		for(int i=1,u,v;i<n;i++)
			u=read(),v=read(),add(u,v);
		dfs(1,0);
		for(int i=0;i<=K;i++)dp[1][i]=g[1][i];
		Dfs(1,0);
		for(int i=1;i<=n;i++)
			for(int j=0;j<=K;j++)add_(cnt[j],dp[i][j]);
	}
}t1,t2;
int Q_P(int x,int y){int R=1;for(;y;y>>=1,x=1LL*x*x%mod)if(y&1)R=1LL*R*x%mod;return R;}
int C(int n,int m){return n<m?0:1LL*fac[n]*inv[m]%mod*inv[n-m]%mod;}
int main() {
	t1.n=read(),t2.n=read(),K=read();
	if(K&1)return puts("0"),0;int k=K;K>>=1,fac[0]=1;
	t1.buildGraph(),t2.buildGraph();
	for(int i=1;i<=k;i++)fac[i]=1LL*fac[i-1]*i%mod;
	inv[k]=Q_P(fac[k],mod-2);
	for(int i=k;i>=1;i--)inv[i-1]=1LL*inv[i]*i%mod;
	for(int i=0;i<=K;i++)
		add_(ans,1LL*C(k,i<<1)*t1.cnt[i]%mod*t2.cnt[K-i]%mod);
	printf("%d\n", ans);
	return 0;
}
