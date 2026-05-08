#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[1005],eot,f[1005][1005],ed[1005][1005];
struct edge{
	int u,v,w;
	inline bool operator < (const edge &B) const {return w>B.w;} 
}e[300005];
struct Edge{
	int t,nxt;
}E[1005];
void add(int u,int v){
	E[++eot]=(Edge){v,head[u]};head[u]=eot; 
}
void dfs2(int y,int x,int w){
	ed[x][y]=ed[y][x]=w;for(int i=head[y];i;i=E[i].nxt)dfs2(E[i].t,x,w);
}
void dfs1(int x,int y,int w){
	dfs2(y,x,w);for(int i=head[x];i;i=E[i].nxt)dfs1(E[i].t,y,w);
}
int fa[1005];
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
int main() {
	for(int T=read(),_t=1;_t<=T;_t++){
		n=read(),m=read(),eot=0,printf("Case #%d: ", _t);
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)ed[i][j]=f[i][j]=0;
		for(int i=1,x,y;i<=m;i++)
			x=read(),y=read(),f[x][y]=1;
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
			if(f[i][j])f[i][j]=read(),e[++eot]=(edge){i,j,f[i][j]};
			else f[i][j]=read();
		}
		m=eot,sort(e+1,e+1+m),eot=0;
		for(int i=1;i<=n;i++)fa[i]=i,head[i]=0;
		for(int i=1,u,v;i<=m;i++){
			u=find(e[i].u),v=find(e[i].v);
			if(u==v)continue;fa[u]=v;
			dfs1(u,v,e[i].w),add(v,u);
		}
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
			if(find(i)!=find(j)&&f[i][j]!=-1){puts("No");goto  no;}
			else if(fa[i]==fa[j]&&ed[i][j]!=f[i][j]){puts("No");goto no;}
		puts("Yes");no:;
	}
	return 0;
}
