/*
如果x+y为奇数，(x,y)->T，容量v[x,y].
如果x+y为偶数，S->(x,y)，容量v[x,y].
并向四个方向的点连边，容量inf.
答案为总收益减去最小割.
*/
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
const int inf=2147483647;
int n,go[4][2]= {{0,1},{0,-1},{1,0},{-1,0}};
int a[31][31],b[31][31],d[100005];
int tot=1,ans,head[100005];
bool ok(int x,int y) {
	if(x<1||x>n||y<1||y>n)return 0;
	return 1;
}
struct edge {
	int t,nxt,w;
} e[10005];
void add(int u,int v,int w) {
	e[++tot]=(edge) {v,head[u],w},head[u]=tot;
	e[++tot]=(edge) {u,head[v],0},head[v]=tot;
}
queue<int> q;
bool bfs() {
	memset(d,-1,sizeof(d));
	q.push(0);
	d[0]=0;
	while(!q.empty()) {
		int t=q.front();
		q.pop();
		for(int i=head[t]; i; i=e[i].nxt) {
			if(d[e[i].t]<0&&e[i].w>0) {
				d[e[i].t]=d[t]+1;
				q.push(e[i].t);
			}
		}
	}
	return d[n*n+1]>0;
}
int dfs(int u,int v,int w) {
	if(u==v)return w;
	int ret=0;
	for(int i=head[u]; i; i=e[i].nxt) {
		if(e[i].w&&d[e[i].t]==d[u]+1) {
			int f=dfs(e[i].t,v,min(w-ret,e[i].w));
			ret+=f;
			e[i].w-=f;
			e[i^1].w+=f;
			if(ret==w)return w;
		}
	}
	if(!ret)d[u]=-1;
	return ret;
}
void dinic() {
	int tmp=0;
	while(bfs())while(tmp=dfs(0,n*n+1,inf))ans-=tmp;
}
int main() {
	n=read();
	rep(i,1,n)rep(j,1,n)
		a[i][j]=read(),ans+=a[i][j];
	int N=(n*n+1)/2,M=0;
	rep(i,1,n)rep(j,1,n) {
		if(!((i+j)&1))b[i][j]=++M;
		else b[i][j]=++N;
	}
	rep(i,1,n)rep(j,1,n) {
		if(!((i+j)&1)) {
			add(0,b[i][j],a[i][j]);
			rep(k,0,3)if(ok(i+go[k][0],j+go[k][1]))
				add(b[i][j],b[i+go[k][0]][j+go[k][1]],inf);
		} else add(b[i][j],n*n+1,a[i][j]);
	}
	dinic();
	printf("%d\n", ans);
	return 0;
}
/*
2
1 2
3 5
*/
