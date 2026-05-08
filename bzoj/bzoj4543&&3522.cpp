//https://www.cnblogs.com/cjyyb/p/9479258.html
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int mxdep[100005],fa[100005],son[100005];
void dfs1(int x,int dep){
	mxdep[x]=1;//mxdep[x]=dep;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		fa[e[i].t]=x,dfs1(e[i].t,dep+1);
		mxdep[x]=max(mxdep[x],mxdep[e[i].t]+1);
		if(mxdep[son[x]]<mxdep[e[i].t])son[x]=e[i].t;
	}
}
ll ans,tmp[4000005],*f[100005],*g[100005],*now=tmp;
void dfs2(int x){
	if(son[x])
		f[son[x]]=f[x]+1,g[son[x]]=g[x]-1,dfs2(son[x]);
	ans+=g[x][0],f[x][0]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x]||e[i].t==son[x])continue;
		f[e[i].t]=now,now+=mxdep[e[i].t]<<1;
		g[e[i].t]=now,now+=mxdep[e[i].t]<<1;
		dfs2(e[i].t);
		for(int j=0;j<mxdep[e[i].t];j++){
			ans+=g[x][j+1]*f[e[i].t][j];
			if(j)ans+=f[x][j-1]*g[e[i].t][j];
		}
		for(int j=0;j<mxdep[e[i].t];j++){
			g[x][j+1]+=f[x][j+1]*f[e[i].t][j];
			if(j)g[x][j-1]+=g[e[i].t][j];
			f[x][j+1]+=f[e[i].t][j];
		}
	}
}
int main() {
	n=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs1(1,1);
	f[1]=now,now+=mxdep[1]<<1;
	g[1]=now,now+=mxdep[1]<<1;
	dfs2(1);
	printf("%lld\n", ans);
	return 0;
}
