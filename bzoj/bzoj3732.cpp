#include<bits/stdc++.h>
#define _ 15005
#define __ 30005
using namespace std;
inline int read() {
	int x=0,f=1,ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,k;
struct edge {
	int x,y,f;
} e[__];
bool cmp(edge A,edge B) {
	return A.f<B.f;
}
int fa[_][20],mx[_][20],dep[_],ffa[_];
int find(int x) {return ffa[x]==x?x:ffa[x]=find(ffa[x]);}
struct Edge {
	int to,f,next;
} a[__];
int head[_],eot;
void add(int x,int y,int z) {
	a[++eot]=(Edge){y,z,head[x]};head[x]=eot;
	a[++eot]=(Edge){x,z,head[y]};head[y]=eot;
}
void dfs(int x) {
	for(int j=1; j<=17; j++) {
		fa[x][j]=fa[fa[x][j-1]][j-1];
		mx[x][j]=max(mx[x][j-1],mx[fa[x][j-1]][j-1]);
	}
	dep[x]=dep[fa[x][0]]+1;
	for(int i=head[x]; i; i=a[i].next) {
		if(a[i].to==fa[x][0])continue;
		fa[a[i].to][0]=x;
		mx[a[i].to][0]=a[i].f;
		dfs(a[i].to);
	}
}
int lca(int x,int y) {
	int ret=0;
	if(dep[x]<dep[y])swap(x,y);
	if(dep[x]>dep[y])for(int j=17; j>=0; j--)
		if(dep[fa[x][j]]>=dep[y])ret=max(ret,mx[x][j]),x=fa[x][j];
	if(x==y)return ret;
	for(int j=17; j>=0; j--)if(fa[x][j]!=fa[y][j]) {
		ret=max(ret,mx[x][j]);
		ret=max(ret,mx[y][j]);
		x=fa[x][j],y=fa[y][j];
	}
	return max(ret,max(mx[x][0],mx[y][0]));
}
int main() {
	n=read(),m=read(),k=read();int i,x,y;
	for(int i=1; i<=m; i++)e[i].x=read(),e[i].y=read(),e[i].f=read();
	sort(e+1,e+m+1,cmp);
	for(int i=1; i<=n; i++)ffa[i]=i;
	for(int i=1,fx,fy; i<=m; i++) {
		fx=find(e[i].x),fy=find(e[i].y);
		if(fx!=fy)ffa[fx]=fy,add(e[i].x,e[i].y,e[i].f);
	}
	for(dfs(1),i=1; i<=k; printf("%d\n",lca(x,y)),i++)x=read(),y=read();
}
