#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,k,a[200005],head[200005],eot;
struct edge{
	int t,nxt;
}e[400005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
long long mxdep[200005],ans;
int fa[200005],son[200005];
void dfs1(int x){
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		fa[e[i].t]=x,dfs1(e[i].t);
		if(mxdep[e[i].t]>mxdep[son[x]])son[x]=e[i].t;
	}
	mxdep[x]=a[x]+mxdep[son[x]];
}
#include<queue>
priority_queue<long long> q;
void dfs2(int x,int Top){
	if(x==Top)q.push(mxdep[x]);
	if(!son[x])return;dfs2(son[x],Top);
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x]&&e[i].t!=son[x])
			dfs2(e[i].t,e[i].t);
}
int main() {
	n=read(),k=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs1(1),dfs2(1,1);
	for(;k--;q.pop())ans+=q.top();
	printf("%lld\n", ans);
	return 0;
}
