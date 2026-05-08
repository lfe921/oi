#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,point[200005],g[200005],head[400005],eot;
struct edge{
	int t,nxt;
}e[800005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int from[400005],fa[400005][20],dep[400005];
void dfs(int x,int id){
	//cout<<"DFS_"<<x<<" "<<id<<endl;
	from[x]=id,dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x][0])continue;
		fa[e[i].t][0]=x;dfs(e[i].t,id);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
struct node{
	int u,v,dep,id;
}a[500005];
int top;long long ans;
bool cmp(node A,node B){
	return A.dep==B.dep?A.id<B.id:A.dep>B.dep; 
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++)g[i]=read(),point[i]=i;
	for(int i=1,u,v;i<=m;i++){
		u=read(),v=read();
		add(n+i,point[u]);
		add(n+i,point[v]);
		point[v]=n+i;
	}
	for(int now=n+m,id=0;now;dfs(now,++id),now--){
		while(fa[now][0])now--;if(!now)break;
	}
	for(int i=1,u,v;i<=k;i++){
		u=read(),v=read();if(from[u]!=from[v])continue;
		a[++top]=(node){u,v,dep[lca(u,v)],i};
	}
	sort(a+1,a+1+top,cmp);
	for(int i=1,tmp;i<=top;i++){
		tmp=min(g[a[i].u],g[a[i].v]);
		g[a[i].u]-=tmp,g[a[i].v]-=tmp;
		ans+=(long long)tmp<<1;
	}
	printf("%lld\n",ans);
	return 0;
}
