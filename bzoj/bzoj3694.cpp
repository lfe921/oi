//http://www.cnblogs.com/aziint/p/8658267.html
#include<bits/stdc++.h>
using namespace std;
#define N 100001
#define rep(i, a, b) for (int i = a; i <= b; i++)
#define INF 0x7fffffff
inline int read() {
    int x = 0; char ch = getchar(); while (!isdigit(ch))  ch = getchar();
    while (isdigit(ch)) x = (x << 1) + (x << 3) + ch - '0', ch = getchar(); return x;
}
int n, m, head[N], tot, cnt, fa[N], dep[N], siz[N], son[N], dis[N], ind, into[N], outo[N], bl[N], val[N << 2], tag[N << 2];
struct edge { int v, w, next; }e[N << 1];
struct edge2 { int u, v, w; }eg[N];
inline void add(int u, int v, int w) { e[++tot].v = v, e[tot].w = w, e[tot].next = head[u], head[u] = tot; }
void dfs(int u) {
    siz[u] = 1;
    for (int i = head[u], v; i; i = e[i].next) if ((v = e[i].v) != fa[u]) {
        dep[v] = dep[u] + 1, fa[v] = u, dis[v] = dis[u] + e[i].w, dfs(v), siz[u] += siz[v];
        if (siz[v] > siz[son[u]]) son[u] = v;
    }
}
void dfs(int u, int top) {
    bl[u] = top, into[u] = ++ind;
    if (son[u]) dfs(son[u], top);
    for (int i = head[u], v; i; i = e[i].next) if ((v = e[i].v) != fa[u] && v != son[u]) dfs(v, v);
    outo[u] = ind;
}
inline int lca(int x, int y) {
    for (; bl[x] != bl[y]; dep[bl[x]]>dep[bl[y]] ? x = fa[bl[x]] : y = fa[bl[y]]);
    return dep[x]<dep[y] ? x : y;
}
#define ls rt << 1
#define rs ls | 1
#define mid (l + r >> 1)
#define Min(a, b) a = min(a, b)
void build(int rt, int l, int r) {
    tag[rt] = INF;
    if (l == r) { val[rt] = INF; return; }
    build(ls, l, mid), build(rs, mid + 1, r);
}
void pushDown(int rt, int l, int r) {
    if (tag[rt] == INF || l == r) return;
    Min(tag[ls], tag[rt]), Min(tag[rs], tag[rt]);
    if (mid == l) Min(val[ls], tag[rt]);
    if (mid + 1 == r) Min(val[rs], tag[rt]);
    tag[rt] = INF;
}
void update(int rt, int l, int r, int L, int R, int v) {
    pushDown(rt, l, r);
    if (l >= L && r <= R) {
        Min(tag[rt], v);
        if (l == r) Min(val[rt], v);
        return;
    }
    if (L <= mid) update(ls, l, mid, L, R, v);
    if (R > mid) update(rs, mid + 1, r, L, R, v);
}
void update(int u, int v, int w) {
    while (bl[u] ^ bl[v]) update(1, 1, n, into[bl[u]], into[u], w), u = fa[bl[u]];
    if (u ^ v) update(1, 1, n, into[v] + 1, into[u], w);
}
int ask(int rt, int l, int r, int p) {
    pushDown(rt, l, r);
    if (l == r) return val[rt];
    if (p <= mid) return ask(ls, l, mid, p);
    else return ask(rs, mid + 1, r, p);
}
int main() {
    n = read(), m = read();
    while (m--) {
        int u = read(), v = read(), w = read(), t = read();
        if (t) add(u, v, w), add(v, u, w);
        else eg[++cnt].u = u, eg[cnt].v = v, eg[cnt].w = w;
    }
    dfs(1), dfs(1, 1), build(1, 1, n);
    for (int i = 1; i <= cnt; i++) {
        int t = lca(eg[i].u, eg[i].v), x = dis[eg[i].u] + dis[eg[i].v] + eg[i].w;
        update(eg[i].u, t, x), update(eg[i].v, t, x);
    }
    for (int i = 2; i <= n; i++) {
        int t = ask(1, 1, n, into[i]);
        if (t ^ INF) printf("%d ", t - dis[i]);
        else printf("-1 ");
    }
    return 0;
}
