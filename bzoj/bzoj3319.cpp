//https://blog.csdn.net/clover_hxy/article/details/72770374
#include<bits/stdc++.h>
#define N 1000010
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int head[N],nxt[N<<1],f[N],mark[N],v[N],dep[N],now;
int x,y,n,eot,m,ans[N],be[N],p[N],fa[N],sum[N],kind;
struct use {int t,p;} e[N<<1];
void add(int x,int y,int p) {
	nxt[++eot]=head[x],head[x]=eot,e[eot].t=y,e[eot].p=p;
	nxt[++eot]=head[y],head[y]=eot,e[eot].t=x,e[eot].p=p;
}
int find(int x) {return f[x]==x?x:f[x]=find(f[x]);}
void dfs(int x) {
	for(int i=head[x]; i; i=nxt[i])
		if(e[i].t!=fa[x]) {
			mark[e[i].t]=e[i].p;
			fa[e[i].t]=x;
			dep[e[i].t]=dep[x]+1;
			dfs(e[i].t);
		}
}
void modify(int x,int y,int k) {
	x=find(x),y=find(y);
	for(;x!=y;x=f[x]) {
		if(dep[x]<dep[y])x^=y^=x^=y;
		if(be[x]==m+1)be[x]=k,f[x]=f[fa[x]];
	}
}
int main() {
	n=read(),m=read(),now=n;
	for(int i=1; i<=n-1; i++)
		x=read(),y=read(),add(x,y,i);
	for(int i=1; i<=n; i++)f[i]=i,be[i]=m+1;
	dfs(1);memset(p,-1,sizeof(p));
	for(int i=1; i<=m; i++) {
		kind=read();if(kind==1)p[i]=read();
		else x=read(),y=read(),modify(x,y,i);
	}
	for(int i=1; i<=n; i++)sum[be[i]]++;
	for(int i=2; i<=m+1; i++)sum[i]+=sum[i-1];
	for(int i=1; i<=n; i++)v[sum[be[i]]--]=i;
	for(int i=1; i<=n; i++)f[i]=i;
	for(int i=m+1; i>=1; i--) {
		if(p[i]!=-1)p[i]=mark[find(p[i])];
		else for(; be[x=v[now]]==i&&now; now--)f[x]=f[fa[x]];
	}
	for(int i=1; i<=m; i++)if(p[i]!=-1)printf("%d\n",p[i]);
	return 0;
}
/*
ÌØ±ðÇÉÃî.  
3 2
1 2
2 3
2 3 1
1 3

1 3
3 -> f[3]=f[2]=2,pd[3]=1
	 f[2]=f[1]=1,pd[2]=1
*/
