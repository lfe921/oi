//https://blog.sengxian.com/solutions/bzoj-3836
#include<bits/stdc++.h>
# define bit(x,i) (((x)/bin[i])%3)
using namespace std;
const int N=20005,M=60005,K=12;
const int inf=1e9;
int n,m,c[N],bin[K],ans,f[K][M];
bool vis[N];
vector<int> G[N];
void cmin(int &x, const int &y) {if(x>y)x=y;}
int dep[N];
bool vd[K];
inline void dfs(int x, int d) {
	vis[x] = 1;
	dep[x] = d;
	fill(f[dep[x]], f[dep[x]] + bin[10], inf);
	if(dep[x] == 0) {
		f[0][0] = c[x];
		f[0][1] = 0;
		f[0][2] = inf;
	} else {
		memset(vd, 0, sizeof vd);
		for (int i=0; i<(signed)G[x].size(); ++i)
			if(vis[G[x][i]]) vd[dep[G[x][i]]] = 1;
		for (int sta = 0; sta < bin[dep[x]]; ++ sta) {
			if(f[dep[x]-1][sta] == inf) continue;
			int nsta = 0;
			bool hv = 0;
			for (int i=0; i<dep[x]; ++i) {
				if(vd[i] && bit(sta, i) == 0) hv = 1;
				if(vd[i] && bit(sta, i) == 1) nsta += bin[i];
			}
			// not choose
			if(hv) cmin(f[dep[x]][sta + bin[dep[x]] * 2], f[dep[x]-1][sta]);
			else cmin(f[dep[x]][sta + bin[dep[x]]], f[dep[x]-1][sta]);
			// choose
			cmin(f[dep[x]][sta + nsta], f[dep[x]-1][sta] + c[x]);
		}
	}
	for (int i=0; i<(signed)G[x].size(); ++i){
		if(!vis[G[x][i]]) {
			dfs(G[x][i], d+1);
			for (int sta=0; sta < bin[dep[x]+1]; ++sta)
				f[dep[x]][sta] = min(f[dep[x]+1][sta], f[dep[x]+1][sta + bin[dep[x]+1] * 2]);
		}
	}
}
inline void solve(int x) {
	dfs(x, 0);ans+=min(f[0][0],f[0][2]);
}
int main() {
	scanf("%d%d", &n, &m);
	bin[0]=1;
	for (int i=1; i<=10; i++)bin[i]=bin[i-1]*3;
	for (int i=1; i<=n; i++)scanf("%d", &c[i]);
	for (int i=1,u,v; i<=m; ++i) {
		scanf("%d%d", &u, &v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	for (int i=1; i<=n; ++i)
		if(!vis[i])solve(i);
	return printf("%d\n", ans),0;
}
