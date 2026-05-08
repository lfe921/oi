#include<cmath>
#include<queue>
#include<cstdio>
#include<cstring>
#include<algorithm>
#define INF 0x7fffffff
using namespace std;
int a[1200010],next[1200010],p[3010],remain[1200010],tot;
int dis[3010],cur[3010];
int ls[3010],rs[3010],ll,rr;
int c[3010],n,S,T,sum,s,mincut;
int gcd(int a,int b) {
	if (!(a%b)) return b;
	else return gcd(b,a%b);
}
inline void add(int x,int y,int flow){
    tot++; a[tot]=y; next[tot]=p[x]; p[x]=tot; remain[tot]=flow;
    tot++; a[tot]=x; next[tot]=p[y]; p[y]=tot; remain[tot]=0;
}
inline bool bfs(int s,int t) {
	queue<int>que;
	memset(dis,-1,sizeof(dis));
	for(int i=s; i<=t; ++i) cur[i]=p[i];
	dis[s]=0;
	que.push(s);
	while(!que.empty()) {
		int u,v;
		u=que.front();
		que.pop();
		v=p[u];
		while(v!=-1) {
			if (remain[v]&&dis[a[v]]<0) {
				dis[a[v]]=dis[u]+1;
				que.push(a[v]);
			}
			v=next[v];
		}
	}
	if(dis[t]<0) return false;
	else return true;
}
inline int dfs(int now,int t,int flow) {
	if (!flow||now==t) return flow;
	int u=cur[now],s1=0,s;
	while(u!=-1) {
		cur[now]=u;
		if (dis[a[u]]==dis[now]+1&&(s=dfs(a[u],t,min(flow,remain[u])))) {
			s1+=s;
			flow-=s;
			remain[u]-=s;
			remain[u^1]+=s;
			if (!flow) break;
		}
		u=next[u];
	}
	return s1;
}
int main() {
	int i,j;
	memset(next,-1,sizeof(next));
	memset(p,-1,sizeof(p));
	scanf("%d",&n);
	T=n+1;
	tot=-1;
	for (i=1; i<=n; ++i) {
		scanf("%d",&c[i]);
		if (c[i]&1)
			add(S,i,c[i]),ls[++ll]=i;
		else add(i,T,c[i]),rs[++rr]=i;
		sum+=c[i];
	}
	for (i=1; i<=ll; ++i)
		for (j=1; j<=rr; ++j) {
			long long k=c[ls[i]]*c[ls[i]]+c[rs[j]]*c[rs[j]];
			long long t=sqrt(k);
			if (t*t==k&&gcd(c[ls[i]],c[rs[j]])==1)
				add(ls[i],rs[j],INF);
		}
	while(bfs(S,T))
		while(s=dfs(S,T,0x7fffffff))
			mincut+=s;
	sum-=mincut;
	printf("%d\n",sum);
	return 0;
}
