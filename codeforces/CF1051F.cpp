#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot,Eot;
struct edge{
	int f,t,nxt,w;
}e[200005],ed[45];
void add(int u,int v,int w){
	e[++eot]=(edge){u,v,head[u],w};head[u]=eot;
	e[++eot]=(edge){v,u,head[v],w};head[v]=eot;
}
int dep[100005],fa[100005][20];
ll dis[100005];
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x][0])continue;
		if(dep[e[i].t])ed[++Eot]=e[i];
		else {
			dis[e[i].t]=dis[x]+e[i].w;
			fa[e[i].t][0]=x,dfs(e[i].t);
		}
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])x^=y^=x^=y;
	if(dep[x]>dep[y])for(int i=17;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	if(x==y)return x;for(int i=17;i>=0;i--)
		if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
#define pii pair<ll,int>
#define MP make_pair
priority_queue<pii,vector<pii>,greater<pii> > q;
bool vis[100005];
struct Dij{
	ll d[100005];
	void getdis(int st){
		for(int i=1;i<=n;i++)
			vis[i]=0,d[i]=1000000000000000000LL;
		q.push(MP(0,st)),d[st]=0;int x;
		for(pii now;!q.empty();){
			now=q.top(),x=now.second;q.pop();
			if(vis[x])continue;vis[x]=1;
			for(int i=head[x];i;i=e[i].nxt){
				if(d[e[i].t]>d[x]+e[i].w){
					d[e[i].t]=d[x]+e[i].w;
					q.push(MP(d[e[i].t],e[i].t));
				}
			}
		}
	}
}d[45];
int main(){
	n=read(),m=read();
	for(int i=1,u,v,w;i<=m;i++)
		u=read(),v=read(),w=read(),add(u,v,w);
	dfs(1);ll w;
	for(int i=1;i<=Eot;i++)d[i].getdis(ed[i].t);
	for(int Q=read(),u,v;Q--;printf("%lld\n", w)){
		u=read(),v=read(),w=dis[u]+dis[v]-(dis[lca(u,v)]<<1);
		for(int i=1;i<=Eot;i++)w=min(w,d[i].d[u]+d[i].d[v]);
	}
	return 0;
}
