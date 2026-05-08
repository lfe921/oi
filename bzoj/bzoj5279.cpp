#include<bits/stdc++.h>
#define lc x<<1
#define rc x<<1|1
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
const int N=5e4+10;
const int inf=0x3f3f3f3f;
int n,m,head[N],eot;
struct edge{
	int t,nxt,id;
}e[N<<1];
void add(int u,int v,int id) {
	e[++eot]=(edge) {v,head[u],id};head[u]=eot;
	e[++eot]=(edge) {u,head[v],id};head[v]=eot;
}
int size[N],son[N],fa[N],dep[N],from[N],tp[N],dfn[N],num,mn[N<<2];
inline void dfs(int x) {
	size[x]=1;
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].t;if(y==fa[x])continue;fa[y]=x;from[e[i].id]=y;
		dep[y]=dep[x]+1;dfs(y);size[x]+=size[y];if(size[y]>size[son[x]])son[x]=y;
	}
}
inline void dfs1(int x,int top) {
	dfn[x]=++num;tp[x]=top;
	if(son[x])dfs1(son[x],top);
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].t;if(y==fa[x]||y==son[x])continue;
		dfs1(y,y);
	}
}
inline void build(int x,int l,int r) {
	mn[x]=inf;if(l==r)return;int mid=(l+r)>>1;
	build(lc,l,mid);build(rc,mid+1,r);
}
inline void pushdown(int x) {
	mn[lc]=min(mn[lc],mn[x]);mn[rc]=min(mn[rc],mn[x]);
}
inline void modify(int x,int l,int r,int l1,int r1,int v) {
	if(l1<=l&&r1>=r) {mn[x]=min(mn[x],v);return;}pushdown(x);int mid=(l+r)>>1;
	if(l1<=mid)modify(lc,l,mid,l1,r1,v);if(r1>mid)modify(rc,mid+1,r,l1,r1,v);
}
inline void dfs(int x,int l,int r) {
	if(l==r)return;pushdown(x);int mid=(l+r)>>1;
	dfs(lc,l,mid);dfs(rc,mid+1,r);
}
inline int query(int x,int l,int r,int p) {
	if(l==r)return mn[x];int mid=(l+r)>>1;
	if(p<=mid)return query(lc,l,mid,p);else return query(rc,mid+1,r,p);
}
int main() {
//	freopen("test.in","r",stdin);
	n=read();m=read();
	for(int i=1,x,y;i<n;++i)
		x=read(),y=read(),add(x,y,i);
	dfs(1);dfs1(1,1);build(1,1,n);
	for(int i=1,x,y,z;i<=m;++i) {
		x=read();y=read();z=read();
		while(tp[x]!=tp[y]) {
			if(dep[tp[x]]<dep[tp[y]])swap(x,y);
			modify(1,1,n,dfn[tp[x]],dfn[x],z);x=fa[tp[x]];
		}
		if(x==y)continue;
		if(dep[x]>dep[y])swap(x,y);modify(1,1,n,dfn[x]+1,dfn[y],z);
	}dfs(1,1,n);
	for(int i=1,id,tmp;i<=eot;i+=2) {
		id=e[i].id;tmp=query(1,1,n,dfn[from[id]]);
		printf("%d\n",tmp==inf?-1:tmp);
	}
	return 0;
}
