#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
void read(int &x) {
	x=0;int f=1;char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=(x<<1)+(x<<3)+ch-'0';
	x*=f;
}
int n,m,ans,val[200005];
int head[200005],to[2000005],nxt[2000005],tot;
int dfn[100005],low[100005],dfs_num,dl[100005],top;
int g[100005],imp,road[200005];
int que[100005],h,tail,dis[200005];
bool vis[100005], flag[200005];
void add(int u,int v) {
	++tot;
	to[tot]=v;
	nxt[tot]=head[u];
	head[u]=tot;
}
void tarjan(int x) {
	dfn[x]=low[x]=++dfs_num;
	dl[++top]=x;
	vis[x]=1;
	for(int e=head[x]; e; e=nxt[e]) {
		if(!dfn[to[e]]) {
			tarjan(to[e]);
			low[x]=min(low[x],low[to[e]]);
		} else if(vis[to[e]]) low[x]=min(low[x],dfn[to[e]]);
	}
	if(dfn[x]==low[x]) {
		++imp;int j;
		do {j=dl[top--];
			g[j]=imp;
			val[imp]+=val[j];
			vis[j]=0;
		} while(j!=x);
	}
}
void topsort() {
	for(int i=n+1; i<=imp; ++i) if(road[i]==0) que[++tail]=i;
	while(h<tail) {
		++h;
		int u=que[h];
		for(int e=head[u]; e; e=nxt[e]) {
			if(!flag[to[e]]) {
				road[to[e]]--;
				if(!road[to[e]]) {
					que[++tail]=to[e];
					flag[to[e]]=1;
				}
			}
			dis[to[e]]=max(dis[to[e]],dis[u]+val[to[e]]);
			ans=max(ans,dis[to[e]]);
		}
	}
}
int main() {
	read(n),read(m);imp=n;
	for(int i=1; i<=n; i++) read(val[i]);
	for(int i=1; i<=m; i++) {
		int u,v;read(u),read(v);
		add(u,v);
	}
	for(int i=1; i<=n; i++) if(!dfn[i]) tarjan(i);
	for(int i=1; i<=n; i++) {
		for(int e=head[i]; e; e=nxt[e]) {
			if(g[i]!=g[to[e]]) {
				add(g[i],g[to[e]]);
				++road[g[to[e]]];
			}
		}
	}
	for(int i=n+1; i<=imp; i++) dis[i]=val[i],ans=max(ans,dis[i]);
	topsort();
	printf("%d", ans);
	return 0;
}
