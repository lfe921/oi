#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,d[100005],c[100005],head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
#define to e[i].t
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
namespace Type_A{
	int f[100005],g[100005];//f:choose fa,g:not choose fa
	void dfs(int x,int pa){
		int d1=d[x]-c[pa],d2=d[x],cost=0;
		for(int i=head[x];i;i=e[i].nxt){
			if(to==pa)continue;dfs(to,x);
			if(f[to]!=g[to])cost+=f[to];
			else cost+=g[to],d1-=c[to],d2-=c[to];
		}
		f[x]=cost+max(0,d1),g[x]=cost+max(0,d2);
	}
	void solve(){
		dfs(1,0);printf("%d\n", g[1]);
	}
}
namespace Type_B{
	int f[2005],g[2005],dp[10005];//dp:son give i energy to fa
	void dfs(int x,int pa){
		for(int i=head[x];i;i=e[i].nxt)if(to!=pa)dfs(to,x);
		int siz=0;dp[0]=0,f[x]=g[x]=2000000000;
		for(int i=head[x];i;i=e[i].nxt){
			if(to==pa)continue;siz+=c[to];
			for(int j=siz-c[to]+1;j<=siz;j++)dp[j]=2000000000;
			for(int j=siz;j>=0;j--)
				dp[j]=j<c[to]?dp[j]+f[to]:min(dp[j]+f[to],dp[j-c[to]]+g[to]);
		}
		for(int i=0;i<=siz;i++){
			f[x]=min(f[x],dp[i]+max(0,d[x]-c[pa]-i));
			g[x]=min(g[x],dp[i]+max(0,d[x]-i));
		}
	}
	void solve(){
		dfs(1,0);printf("%d\n", g[1]);
	}
}
int main(){
	n=read();int mxc=0;
	for(int i=1;i<=n;i++)d[i]=read();
	for(int i=1;i<=n;i++)
		c[i]=read(),mxc|=c[i]>1;
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	mxc?Type_B::solve():Type_A::solve();
	return 0;
}
