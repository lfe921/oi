#include<bits/stdc++.h>
#define LL long long
#define MAXN 300005
#define MAXM 600005
#define rep(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
int n,m,ecnt,first[MAXN],next[MAXM],to[MAXM],f[MAXN][20],deep[MAXN];
int ans[MAXN],val[MAXN],tong[MAXN],MAXD,w[MAXN],num[1000011];
vector<int>vec[MAXN],vec2[MAXN],vec3[MAXN];
struct node {
	int s,t,lca,len;
} a[MAXN];
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
void adde(int x,int y) {
	next[++ecnt]=first[x];
	first[x]=ecnt;
	to[ecnt]=y;
}
inline void init(int x,int fa) {
	for(int i=first[x]; i; i=next[i]) {
		int v=to[i];
		if(v==fa) continue;
		deep[v]=deep[x]+1;
		init(v,x);
		f[v][0]=x;
	}
}
int lca(int x,int y) {
	if(deep[x]<deep[y]) swap(x,y);
	int t=0;while((1<<t)<=deep[x]) t++;t--;
	for(int i=t; i>=0; i--) if(deep[x]-(1<<i)>=deep[y]) x=f[x][i];
	if(x==y) return y;
	for(int i=t; i>=0; i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
void dfs(int x,int fa) {
	int now=w[x]+deep[x],cun;
	if(now<=MAXD) cun=tong[now];
	for(int i=first[x]; i; i=next[i]) {
		int v=to[i];
		if(v==fa) continue;
		dfs(v,x);
	}
	tong[deep[x]]+=val[x];
	if(now<=MAXD) ans[x]=tong[now]-cun;
	for(int i=0,ss=vec[x].size(); i<ss; i++) tong[deep[vec[x][i]]]--;
}
inline void DFS(int x,int fa) {
	int now=deep[x]-w[x],cun;
	now+=MAXN;//防止数组下标出现负数  
	cun=num[now];
	for(int i=first[x]; i; i=next[i]) {
		int v=to[i];
		if(v==fa) continue;
		DFS(v,x);
	}
	for(int i=0,ss=vec2[x].size(); i<ss; i++) num[MAXN+vec2[x][i]]++;
	ans[x]+=num[now]-cun;
	for(int i=0,ss=vec3[x].size(); i<ss; i++) num[MAXN+vec3[x][i]]--;
}
int main() {
	n=read(),m=read();
	rep(i,1,n-1) {
		int x=read(),y=read();
		adde(x,y),adde(y,x);
	}
	rep(i,1,n)w[i]=read();
	deep[1]=1;init(1,0);
	rep(i,1,n) MAXD=max(MAXD,deep[i]);
	rep(j,1,19)rep(i,1,n)f[i][j]=f[f[i][j-1]][j-1];
	rep(i,1,m) {
		a[i].s=read(),a[i].t=read(),val[a[i].s]++;
		a[i].lca=lca(a[i].s,a[i].t);
		a[i].len=deep[a[i].s]+deep[a[i].t]-deep[a[i].lca]*2;
		vec[a[i].lca].push_back(a[i].s);
	}
	dfs(1,0);
	for(int i=1; i<=m; i++) {
		vec2[a[i].t].push_back(deep[a[i].t]-a[i].len);
		vec3[a[i].lca].push_back(deep[a[i].t]-a[i].len);
	}
	DFS(1,0);
	for(int i=1; i<=m; i++) if(deep[a[i].s]-deep[a[i].lca]==w[a[i].lca]) ans[a[i].lca]--;
	for(int i=1; i<=n; i++) printf("%d ",ans[i]);
	return 0;
}
