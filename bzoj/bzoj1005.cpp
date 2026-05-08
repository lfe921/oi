//http://www.cnblogs.com/zhj5chengfeng/archive/2013/08/23/3278557.html
#include <bits/stdc++.h>
using namespace std;
int d[1005];
struct bigint {
	int a[7000], len;
	bigint() {
		memset(a, 0, 28000), len = 1;
	}
	bigint operator* (const int &rhs) const {
		bigint ans;
		ans.len = len + 6;
		for(int i = 1; i <= len; ++i)
			ans.a[i] += a[i] * rhs;
		for(int i = 1; i < ans.len; ++i)
			if(ans.a[i] > 9) {
				ans.a[i + 1] += ans.a[i] / 10;
				ans.a[i] %= 10;
			}
		while(!ans.a[--ans.len]);
		return ans;
	}
	bigint operator/ (const int &rhs) const {
		bigint ans;
		ans = *this, ++ans.len;
		for(int i = ans.len; i; --i) {
			ans.a[i - 1] += ans.a[i] % rhs * 10;
			ans.a[i] /= rhs;
		}
		while(!ans.a[--ans.len]);
		return ans;
	}
};
int main() {
	int n, sum = 0, cnt = 0;
	bigint ans;
	scanf("%d", &n);
	for(int i = 1; i <= n; ++i) {
		scanf("%d", d + i);
		if(!d[i]) {
			puts("0");
			return 0;
		}
		if(~d[i]) ++cnt, sum += d[i] - 1;
	}
	if(sum > 2 * n - 2) {
		puts("0");
		return 0;
	}
	ans.a[1] = 1;
	for(int i = n - 1 - sum; i < n - 1; ++i)
		ans = ans * i;
	for(int i = 1; i <= n - 2 - sum; ++i)
		ans = ans * (n - cnt);
	for(int i = 1; i <= n; ++i)
		for(int j = 2; j <= d[i] - 1; ++j)
			ans = ans / j;
	for(int i = ans.len; i; --i)
		printf("%d", ans.a[i]);
	puts("");
	return 0;
}
