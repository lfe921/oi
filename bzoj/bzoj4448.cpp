/*
首先遍历得到dfs序列，离线后按照C排序再从小到大插入和查询. 
每一次相当于单点修改和链上查询，然后用树状数组来维护区间修改单点查询就好了.  

这道题目其实是可以在线的，C相当于一个颜色, 
然后把dfs序列改成括号序列(这样就不会有多次修改重复用一个东西了). 
使用带修改的主席树（树状数组套可持久化线段树）或者权值线段树套平衡树即可。不过主席树很可能会MLE. 
*/
#include<bits/stdc++.h>
#define _ 200005
using namespace std;
inline int read(){
	int x=0;char ch=getchar();for(;ch<'0'||ch>'9';ch=getchar());
	for(;ch>='0'&&ch<='9';ch=getchar()) x=x*10+ch-'0'; return x;
}
int n,m,eot,head[_],cnt;
struct edge{
	int t,nxt;
}e[_];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
struct node{
	int x,y,z,id,k;
}a[_];
struct ans{
	int x,y;
}ans[_];
int idx,fa[_],siz[_],dep[_],son[_],top[_],in[_],out[_];
void dfs(int x){
	siz[x]=1,dep[x]=dep[fa[x]]+1;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].t!=fa[x]){
		fa[e[i].t]=x;dfs(e[i].t);
		siz[x]+=siz[e[i].t];
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
void dfs2(int x,int topp){
	in[x]=++idx,top[x]=topp;
	if(son[x])dfs2(son[x],topp);
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x]||e[i].t==son[x])continue;
		dfs2(e[i].t,e[i].t);
	}
	out[x]=idx;
}
int c[_];
void ins(int x,int t){
	for(;x<=n;x+=x&-x)c[x]+=t;
}
int getsum(int x){
	int t=0;for(; x; x-=x&-x)t+=c[x];return t;
}
int lca(int x,int y){
	for(; top[x]!=top[y]; x=fa[top[x]])
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
	return(dep[x]<dep[y])?x:y;
}
bool cmp(node u,node v){return u.z==v.z?u.k<v.k:u.z<v.z;}
int main(){
	n=read();
	for(int i=1; i<=n; i++){
		int x=read();if(x)add(x,i);
	}
	dfs(1);dfs2(1,1);
	m=read();
	for(int i=1; i<=m; i++){
		a[i].k=read();
		if(a[i].k==1){
			a[i].x=read(); a[i].y=read();
			a[i].z=i-read(); a[i].id=++cnt;
		} else{
			a[i].x=read(); a[i].z=i;
		}
	}
	sort(a+1,a+m+1,cmp);
	for(int i=1; i<=m; i++){
		if(a[i].k==1){
			int u=lca(a[i].x,a[i].y),v=fa[u];
			ans[a[i].id].x=dep[a[i].x]+dep[a[i].y]-dep[u]-dep[v];
			ans[a[i].id].y=getsum(in[a[i].x])+getsum(in[a[i].y])-getsum(in[u])-getsum(in[v]);
		} else{
			ins(in[a[i].x],1); ins(out[a[i].x]+1,-1);
		}
	}
	for(int i=1; i<=cnt; i++) printf("%d %d\n",ans[i].x,ans[i].y);
	return 0;
}
/*
7
0 1 1 2 2 3 3 
6
1 4 7 0
2 1
2 4
2 7
1 4 7 1
1 4 7 3
*/
