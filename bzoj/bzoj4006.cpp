/*
裸的状压DP.
令f(S)表示包含颜色集合S的最小斯坦纳生成森林的值,
于是有 f(S)=min{f(S),f(s)+f(S-s)}(s是S子集)
然后嘛。。。还是裸的斯坦纳树搞搞。。。又是个状压.
貌似会TLE的,然后PoPoQQQ大爷分析了一番，说，大概1E的复杂度，不会T!
*/
/*
题目所求斯坦纳森林. 
如果我们知道满足颜色集合S连通的最小值g[S]，则有转移式: 
G[S]=min{ g[s] , G[S’]+G[S-S’] }. 
则G[(1<<C)-1]即答案，G[S]定义为使得颜色集合S中所有相同颜色的点都连通的最小值. 
这里的g[S]，其实就是一棵包含S中所有颜色的斯坦纳树，即求一棵包含所有颜色在S中的点的斯坦纳树，我们设f[i][st]为在i点且包含点集为st的最小花费则有转移式: 
f[i][st]=min{ f[i][st’]+f[i][st-st’] }. 
f[i][st]=min{ f[i’][st]+weight(i,i’) }. 
两次状压DP bingo. 
*/
#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
const int M = 3e3 + 5;
const int N = 1e3 + 5;
const int K = 25;
const int Sz_q = N * 64;
const int inf = 0x3f3f3f3f;
struct edge {
	int next, to, v;
	edge(int _n = 0, int _t = 0, int _v = 0) : next(_n), to(_t), v(_v) {}
} e[M << 1];
struct point {
	int c, w;
	inline void get() {c = read(), w = read();}
	inline bool operator < (const point &p) const {return c < p.c;}
} p[K];
int n, m, k, c, cnt;
int first[N], tot;
int f[1024][N], g[32];
int l, r, q[Sz_q], v[N];
inline void Add_Edges(int x, int y, int z) {
	e[++tot] = edge(first[x], y, z), first[x] = tot;
	e[++tot] = edge(first[y], x, z), first[y] = tot;
}
void spfa(int *dis) {
	static int x, p;
	while (l != (r + 1) % Sz_q) {
		p = q[l], v[p] = 0, ++l %= Sz_q;
		for (x = first[p]; x; x = e[x].next){
			int y=e[x].to;
			if (dis[p] + e[x].v < dis[y]) {
				dis[y] = dis[p] + e[x].v;
				if (!v[y]) {
					v[y] = 1;
					if (dis[y] < dis[q[l]]) q[(l += Sz_q - 1) %= Sz_q] = y;
					else q[++r %= Sz_q] = y;
				}
			}
		}
	}
}
int work() {
	static int S, s, i, res;
	for (S = 1; S < 1 << cnt; ++S) {
		for (i = 1; i <= n; ++i) {
			for (s = S & (S - 1); s; (--s) &= S)
				f[S][i] = min(f[S][i], f[s][i] + f[S ^ s][i]);
			if (f[S][i] != inf) q[++r %= Sz_q] = i;
		}
		spfa(f[S]);
	}
	for (res = inf, i = 1; i <= n; ++i)
		res = min(res, f[(1 << cnt) - 1][i]);
	return res;
}
int main() {
	int i, x, y, z, S, s, nowc;
	n = read(), m = read(), k = read();
	for (i = 1; i <= m; ++i) {
		x = read(), y = read(), z = read();
		Add_Edges(x, y, z);
	}
	for (i = 1; i <= k; ++i) p[i].get();
	sort(p + 1, p + k + 1);
	for (nowc = -1, c = 0, i = 1; i <= k; ++i) {
		if (p[i].c != nowc) nowc = p[i].c, ++c;
		p[i].c = c;
	}
	memset(g, 0x3f, sizeof(g));
	for (S = 1; S < 1 << c; ++S) {
		for (cnt = 0, i = 1; i <= k; ++i)
			if (S & (1 << (p[i].c - 1))) ++cnt;
		memset(f, 0x3f, sizeof(f[0][0]) * N * (1 << cnt));
		for (cnt = 0, i = 1; i <= k; ++i)
			if (S & (1 << (p[i].c - 1))) f[1 << cnt++][p[i].w] = 0;
		g[S] = work();
	}
	for (S = 1; S < 1 << c; ++S)
		for (s = S & (S - 1); s; (--s) &= S)
			g[S] = min(g[S], g[s] + g[S ^ s]);
	printf("%d\n", g[(1 << c) - 1]);
	return 0;
}
