#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define maxn 100005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,aa,bb,length,query,ans;
struct Edge{
	int f,t,dis;
}ed[300005];
bool cmp(Edge A,Edge B){
	return A.dis<B.dis;
}
struct edge{
	int t,nxt,dis;
}e[200005];
int tot,head[maxn];
void add(int u,int v,int w){
	e[++tot]=(edge){v,head[u],w};
	head[u]=tot;
}
int fa[maxn],f[maxn][20],mxd[maxn][20],dep[maxn];
int findfa(int x){
	return x==fa[x]?x:fa[x]=findfa(fa[x]);
}
void dfs(int x,int pa){
	dep[x]=dep[pa]+1;
	rep(i,1,17)f[x][i]=f[f[x][i-1]][i-1];
	rep(i,1,17)mxd[x][i]=max(mxd[x][i-1],mxd[f[x][i-1]][i-1]);
//	cout<<x<<" "<<dep[x]<<" "<<f[x][0]<<" "<<mxd[x][0]<<endl;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		f[e[i].t][0]=x;mxd[e[i].t][0]=e[i].dis;
		dfs(e[i].t,x);
	}
}
int lca(int a,int b){
	ans=0;
	if(dep[a]<dep[b])swap(a,b);
	dep(i,17,0)if(dep[f[a][i]]>=dep[b])
		ans=max(ans,mxd[a][i]),a=f[a][i];
	if(a==b)return ans;
	dep(i,17,0)if(f[a][i]!=f[b][i]){
		ans=max(ans,mxd[a][i]);
		ans=max(ans,mxd[b][i]);
		a=f[a][i],b=f[b][i];
	}
	ans=max(ans,max(mxd[a][0],mxd[b][0]));
	return ans;
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++){
		ed[i].f=read(),ed[i].t=read();ed[i].dis=read();
	}
	sort(ed+1,ed+1+m,cmp);
	rep(i,1,n)fa[i]=i;
	for(int i=1;i<=m;i++){
		int fx=findfa(ed[i].f),fy=findfa(ed[i].t);
		if(fx!=fy){
			add(ed[i].f,ed[i].t,ed[i].dis);
			add(ed[i].t,ed[i].f,ed[i].dis);
			fa[fy]=fx;if(tot==2*n-1)break;
		}
	}
	rep(i,1,n)if(!dep[i])dfs(i,0);
//	rep(i,1,n)rep(j,0,17){
//		cout<<i<<" "<<j<<" "<<f[i][j]<<endl;
//	}
	query=read();
	while(query--){
		int fr=read(),to=read();
		if(findfa(fr)!=findfa(to))printf("impossible\n");
		else printf("%d\n", lca(fr,to));
	}
	return 0;
}
