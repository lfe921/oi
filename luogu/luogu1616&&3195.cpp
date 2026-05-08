#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#define maxn 100001
using namespace std;
int t[maxn],v[maxn],f[maxn];
int main() {
	int tt,m;
	scanf("%d%d", &tt, &m);
	for(int i=1; i<=m; i++)
		scanf("%d%d", &t[i], &v[i]);
	for(int i=1; i<=m; i++)
		for(int j=t[i]; j<=tt; j++)
			f[j]=max(f[j],f[j-t[i]]+v[i]);
	printf("%d", f[tt]);
	return 0;
}
/*3195题题解
inline int read() {
	int res = 0;
	bool bo = 0;
	char c;
	while (((c = getchar()) < '0' || c > '9') && c != '-');
	if (c == '-') bo = 1;
	else res = c - 48;
	while ((c = getchar()) >= '0' && c <= '9')
		res = (res << 3) + (res << 1) + (c - 48);
	return bo ? ~res + 1 : res;
}
typedef long long ll;
const int N = 5e4 + 5;
int n, H, T, L, que[N];
ll f[N], a[N], b[N], X[N], Y[N];
bool check(int p1, int p2, int p3) {
	return (X[p2] - X[p3]) * (Y[p1] - Y[p3]) - (X[p1] - X[p3])
	       * (Y[p2] - Y[p3]) >= 0; // 根据叉积判断p1p2的斜率是否大于p2p3的斜率
}
ll calc(int x, int y) {
	return f[x] + b[x] * b[x] - 2ll * a[y] * b[x];
}
int main() {
	int i;
	n = read();
	L = read();
	H = T = 1;
	for (i = 1; i <= n; i++) {
		b[i] = b[i - 1] + read() + 1;
		a[i] = b[i] - L - 1;
	}
	for (i = 1; i <= n; i++) {
		while (H < T && calc(que[H], i) >= calc(que[H + 1], i)) H++;
		f[i] = calc(que[H], i) + a[i] * a[i];
		X[i] = b[i];
		Y[i] = f[i] + b[i] * b[i];
		while (H < T && check(que[T - 1], que[T], i)) T--;
		que[++T] = i;
	}
	cout << f[n] << endl;
	return 0;
}*/
