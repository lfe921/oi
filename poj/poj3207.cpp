#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
#define MAXN 1005
#define MAXM 2000005
#define INF 1000000000
using namespace std;
int n, m, e, head[MAXN];
int dfn[MAXN], low[MAXN], index, instack[MAXN], scc;
int top, st[MAXN], fa[MAXN];
int x[MAXN], y[MAXN];
struct Edge {
	int v, next;
} edge[MAXM];
void init() {
	e = index = scc = top = 0;
	memset(dfn, 0, sizeof(dfn));
	memset(instack, 0, sizeof(instack));
	memset(head, -1, sizeof(head));
}
void insert(int x, int y) {
	edge[e].v = y;
	edge[e].next = head[x];
	head[x] = e++;
}
void tarjan(int u) {
	int v;
	instack[u] = 1;
	st[++top] = u;
	dfn[u] = low[u] = ++index;
	for(int i = head[u]; i != -1; i = edge[i].next) {
		v = edge[i].v;
		if(!dfn[v]) {
			tarjan(v);
			low[u] = min(low[u], low[v]);
		} else if(instack[v]) low[u] = min(low[u], dfn[v]);
	}
	if(dfn[u] == low[u]) {
		scc++;
		do {
			v = st[top--];
			instack[v] = 0;
			fa[v] = scc;
		} while(v != u);
	}
}
void build() {
	for(int i = 1; i <= m; i++) {
		scanf("%d%d", &x[i], &y[i]);
		x[i]++;
		y[i]++;
		if(x[i] > y[i]) swap(x[i], y[i]);
	}
	for(int i = 1; i <= m; i++)
		for(int j = i + 1; j <= m; j++)
			if((x[i] <= x[j] && y[i] >= x[j] && y[i] <= y[j]) || (x[i] >= x[j] && x[i] <= y[j] && y[i] >= y[j])) {
				insert(i, j + m);
				insert(j, i + m);
				insert(i + m, j);
				insert(j + m, i);
			}
	n = 2 * m;
}
bool check() {
	for(int i = 1; i <= m; i++)
		if(fa[i] == fa[i + m]) return false;
	return true;
}
void solve() {
	for(int i = 1; i <= n; i++)
		if(!dfn[i]) tarjan(i);
	if(check()) printf("panda is telling the truth...\n");
	else printf("the evil panda is lying again\n");
}
int main() {
	scanf("%d%d", &n, &m);
	init();
	build();
	solve();
	return 0;
}
