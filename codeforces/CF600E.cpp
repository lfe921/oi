#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline int min(const int &x,const int &y) {return x<y?x:y;}
inline int max(const int &x,const int &y) {return x>y?x:y;}
inline bool updmn(int &x,const int &y){return x<y?1:x=y,0;}
inline bool updmx(int &x,const int &y){return x>y?1:x=y,0;}
int n,m,head[100005],eot,c[100005];
struct edge{
	int t,nxt;
}e[200005];
#define to e[i].t
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[100005],son[100005],siz[100005];
void dfs1(int x){
	siz[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(to==fa[x])continue;
		fa[to]=x,dfs1(to),siz[x]+=siz[to];
		if(siz[son[x]]<siz[to])son[x]=to;
	}
}
long long sum,mx,ans[100005],cnt[100005];
bool vis[100005];
void modify(int x,int val){
	cnt[c[x]]+=val;
	if(val>0&&cnt[c[x]]>=mx){
		if(cnt[c[x]]>mx)mx=cnt[c[x]],sum=c[x];
		else sum+=c[x];
	}
	for(int i=head[x];i;i=e[i].nxt)
		if(to!=fa[x]&&!vis[to])modify(e[i].t,val);
}
void dfs2(int x,bool is){//是不是重儿子 
	for(int i=head[x];i;i=e[i].nxt){
		if(to!=fa[x]&&to!=son[x])dfs2(to,0);
	}
	if(son[x])dfs2(son[x],1),vis[son[x]]=1;
	modify(x,1),ans[x]=sum;
	if(son[x])vis[son[x]]=0;
	if(!is)modify(x,-1),sum=mx=0;
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)c[i]=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs1(1),dfs2(1,0);
	for(int i=1;i<=n;i++)
		printf("%lld%c", ans[i], i==n?'\n':' ');
	return 0;
}
