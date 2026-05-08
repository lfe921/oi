#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[300005],eot,mxdis,ans;
struct edge{
	int t,nxt,w;
}e[600005];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
int fa[300005][20],dep[300005],w[300005],dis[300005];
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=18;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x][0])continue;
		w[e[i].t]=e[i].w,fa[e[i].t][0]=x;
		dis[e[i].t]=dis[x]+e[i].w,dfs(e[i].t);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])x^=y^=x^=y;
	if(dep[x]>dep[y])for(int i=18;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	if(x==y)return x;for(int i=18;i>=0;i--)
		if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
struct road{
	int f,t,fa,d;
	void init(){f=read(),t=read(),fa=lca(f,t),d=dis[f]+dis[t]-(dis[fa]<<1),mxdis=max(mxdis,d);}
}r[300005];
int vis[300005],vis_sum,DIS;
void Dfs(int x){
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x][0])Dfs(e[i].t),vis[x]+=vis[e[i].t];
	if(vis[x]==vis_sum)DIS=max(DIS,w[x]);
}
bool check(int Dis){
	for(int i=1;i<=n;i++)vis[i]=0;vis_sum=mxdis=DIS=0;
	for(int i=1;i<=m;i++)if(r[i].d>Dis)
		vis[r[i].f]++,vis[r[i].t]++,vis[r[i].fa]-=2,vis_sum++,mxdis=max(mxdis,r[i].d-Dis);
	Dfs(n);return DIS>=mxdis;
}
int main() {
	int mx=0;n=read(),m=read();for(int i=1,u,v,w;i<n;i++)
		u=read(),v=read(),w=read(),add(u,v,w),mx=mx>w?mx:w;
	dfs(n);for(int i=1;i<=m;i++)r[i].init();
	for(int l=mxdis-mx,r=mxdis,mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
		check(mid)?ans=mid,r=mid-1:l=mid+1;
	printf("%d\n", ans);
	return 0;
}
