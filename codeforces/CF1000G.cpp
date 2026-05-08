#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline ll min(const ll &x,const ll &y) {return x<y?x:y;}
inline ll max(const ll &x,const ll &y) {return x>y?x:y;}
inline int updmn(ll &x,const ll &y){return x<y?1:x=y,0;}
inline int updmx(ll &x,const ll &y){return x>y?1:x=y,0;}
int n,Q,head[300005],eot,a[300005];
struct edge{
	int t,nxt,w;
}e[600005];
#define to e[i].t
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
ll edv[300005],tofa[300005];
ll down[300005];//以x为起点和终点，从x到x的子树中最大的收益. 
int fa[300005][20],dep[300005];
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1,down[x]=a[x];
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(to==fa[x][0])continue;
		fa[to][0]=x,dfs(to),edv[to]=e[i].w;
		tofa[to]=max(0LL,down[to]-2LL*e[i].w);
		down[x]+=tofa[to]; 
	}
}
ll toroot[300005];//从x到根，可以在途中任意节点的任意子树中随便走的最大收益. 
ll up[300005];//走x的父亲一部分的最大受益. 
void dfs2(int x){
	toroot[x]=toroot[fa[x][0]]+down[fa[x][0]]-tofa[x]-edv[x];
	up[x]=max(0LL,up[fa[x][0]]+down[fa[x][0]]-tofa[x]-2LL*edv[x]);
	for(int i=head[x];i;i=e[i].nxt)if(to!=fa[x][0])dfs2(to);
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int main(){
	n=read(),Q=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,u,v,w;i<n;i++)
		u=read(),v=read(),w=read(),add(u,v,w);
	dfs(1),dfs2(1);
	for(int x,y,z;Q--;){
		x=read(),y=read(),z=lca(x,y);
		printf("%lld\n", toroot[x]-toroot[z]+toroot[y]-toroot[z]+down[x]+down[y]-down[z]+up[z]);
	}
	return 0;
}
