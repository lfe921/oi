/*
因为正方形长度可以是奇数也可以是偶数, 讨论很讨厌, 所以我们先把原来矩阵两两之间填上0, 变成(2 * N - 1) * (2 * M - 1)的矩阵.
这样我们就只用考虑正方形变长为奇数的情况, 也就是说我们需要统计以每个合法位置为中心的"回文"正方形个数.
于是我们可以求出一个中心(i, j), 在只考虑向左的方向时, left[i][j]记录它最长能延伸多远. 同理可以定义right[i][j], up[i][j], down[i][j]. 这样min(left[i][j], right[i][j], up[i][j], down[i][j]) * 2 + 1就是以(i, j) 为中心时的正方形边长, 这时按(i, j)是否为0分类讨论一下就可以统计答案了.
我们考虑计算left[i][j](其他几个和这个差不多), 计算这个我们需要另外一个值, col[j][i], 即在第j列上, 以第i行这个元素为中心的最长回文串长度除以2. 那么我们有
left[i][j] = min{k | v[k][j] >= j - k, k <= j}, v[k][j]表示col[k][i]到col[j][i]的最小值, v数组可以用ST算法实现.
直接求复杂度显然太高, 但注意到随k增大, v[k][j]不减, j - k递减, 于是可以通过某种二分计算出k的值. 很遗憾的是, 该算法超时了.
我们考虑left[i][j] = p, left[i][j + 1] = q, 有v[p][j] >= j - p, v[q][j + 1] >= (j + 1) - q, 若q < p, 则有v[p][j] >= v[q][j] >= v[q][j + 1] >= (j + 1) - q > j - q, 注意到不等式链条中有一个v[q][j] > j - q, 那么left[i][j]应该不大于q, 这样就导出了矛盾. 所以我们证明了, left[i][j]随j增加是不减的!!!
既然有单调性, 我们只需每次记录决策就可以了. 这样就可以过了.
在上述过程中我们提到了col[j][i], 类似的还有row[i][j], 问题转化为求一串数, 以每个数为中心的最长回文串长度. 这是个经典问题, 用Manacher算法就可以完美解决了.
*/
#include <cstdio>
#include <cstring>
template<class T>
inline T min(T a, T b) {return (a < b ? a : b);}
const int kMaxN = 1000, kMaxM = 1000;
const int kMaxR = kMaxN * 2 - 1, kMaxC = kMaxM * 2 - 1;
const int kBufSize = 1999;
int n, m, v[kMaxR][kMaxC];
int row[kMaxR][kMaxC], col[kMaxC][kMaxR];
int tmp[kBufSize];
int g[11][kBufSize], log2[kBufSize + 1];
int f[kMaxR][kMaxC];
void PreCalc(int *arr, int sz) {
	for (int i = 1, k = 0; i < sz; ++ i) {
		int p = k + arr[k];
		if (p > i && i + arr[2 * k - i] < p) arr[i] = arr[2 * k - i];
		else {
			if (p > i) arr[i] = p - i;
			while (i - arr[i] - 1 >= 0 && i + arr[i] + 1 < sz && tmp[i - arr[i] - 1] == tmp[i + arr[i] + 1]) ++ arr[i];
			k = i;
		}
	}
}
inline int AskMin(int l, int r) {
	int st = log2[r - l + 1];
	return min(g[st][l], g[st][r - (1 << st) + 1]);
}
int main() {
	for (int i = 2; i <= kBufSize; ++ i) {
		log2[i] = log2[i - 1];
		if (!(i & (i - 1))) ++ log2[i];
	}
	scanf("%d%d", &n, &m);
	n = n * 2 - 1, m = m * 2 - 1;
	for (int i = 0; i < n; i += 2)
		for (int j = 0; j < m; j += 2) scanf("%d", &v[i][j]);
	for (int i = 0; i < n; ++ i) {
		for (int j = 0; j < m; ++ j) tmp[j] = v[i][j];
		PreCalc(row[i], m);
	}
	for (int j = 0; j < m; ++ j) {
		for (int i = 0; i < n; ++ i) tmp[i] = v[i][j];
		PreCalc(col[j], n);
	}
	memset(f, 0x3f, sizeof(f));
	for (int i = 0; i < n; ++ i) {
		for (int j = 0; j < m; ++ j) g[0][j] = col[j][i];
		for (int k = 1; (1 << k) <= m; ++ k)
			for (int j = 0; j < m; ++ j) {
				g[k][j] = g[k - 1][j];
				if (j + (1 << (k - 1)) < m) g[k][j] = min(g[k][j], g[k - 1][j + (1 << (k - 1))]);
			}
		for (int j = 0, las = 0; j < m; ++ j) {
			while (AskMin(las, j) < j - las) ++ las;
			f[i][j] = min(f[i][j], j - las);
		}
		for (int j = m - 1, las = m - 1; j >= 0; -- j) {
			while (AskMin(j, las) < las - j) -- las;
			f[i][j] = min(f[i][j], las - j);
		}
	}
	for (int j = 0; j < m; ++ j) {
		for (int i = 0; i < n; ++ i) g[0][i] = row[i][j];
		for (int k = 1; (1 << k) <= n; ++ k)
			for (int i = 0; i < n; ++ i) {
				g[k][i] = g[k - 1][i];
				if (i + (1 << (k - 1)) < n) g[k][i] = min(g[k][i], g[k - 1][i + (1 << (k - 1))]);
			}
		for (int i = 0, las = 0; i < n; ++ i) {
			while (AskMin(las, i) < i - las) ++ las;
			f[i][j] = min(f[i][j], i - las);
		}
		for (int i = n - 1, las = n - 1; i >= 0; -- i) {
			while (AskMin(i, las) < las - i) -- las;
			f[i][j] = min(f[i][j], las - i);
		}
	}
	int ans = 0;
	for (int i = 0; i < n; ++ i)
		for (int j = 0; j < m; ++ j)
			if (v[i][j])
				ans += (f[i][j] >> 1) + 1;
			else if ((i & 1) && (j & 1))
				ans += (f[i][j] + 1) >> 1;
	printf("%d\n", ans);
	return 0;
}
