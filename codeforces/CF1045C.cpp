#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,Q,head[100005],eot;
struct edge{
	int t,nxt;
}e[1000005],E[400005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int dfn[100005],low[100005],idx;
int stk[100005],top,scc,TOP;
int Head[200005],Eot;
void Add(int u,int v){
	E[++Eot]=(edge){v,Head[u]};Head[u]=Eot;
	E[++Eot]=(edge){u,Head[v]};Head[v]=Eot;
}
void tarjan(int x,int pa){
	dfn[x]=low[x]=++idx,stk[++top]=x;
	for(int i=head[x];i;i=e[i].nxt){
		if(!dfn[e[i].t]){
			tarjan(e[i].t,x),low[x]=min(low[x],low[e[i].t]);
			if(dfn[x]<=low[e[i].t]){
				Add(++scc,x);int tmp=0;
				do{
					tmp=stk[top--],Add(scc,tmp);
				}while(tmp!=e[i].t);
			}
		}
		else if(e[i].t!=pa)low[x]=min(low[x],dfn[e[i].t]);
	}
}
int fa[200005][20],dep[200005];
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=Head[x];i;i=E[i].nxt)
		if(E[i].t!=fa[x][0])fa[E[i].t][0]=x,dfs(E[i].t);
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;for(int i=17;i>=0;i--)
		if(fa[u][i]^fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int main(){
	scc=n=read(),m=read(),Q=read();
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),add(u,v);
	tarjan(1,0),dfs(1);
	for(int u,v;Q--;){
		u=read(),v=read();
		printf("%d\n", (dep[u]+dep[v]-(dep[lca(u,v)]<<1))>>1);
	}
	return 0;
}
