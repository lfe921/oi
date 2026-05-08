//首先从(0,0)到 (n,m)是右走 n步， 上走 m步。方案数是在 n个数中 n+1个空中插 m个数，组合数是C(m,n+m)。
//然后从中减去穿过 y=x这条线的那些方案数就好了。
//但是这个很难求，而若要求 [ 不经过 ] 则就可以有特别的技巧了。
//假设第一步向上，那么最终无论如何都要经过这条线，因为向上已经走一步，所以需要去掉的方案数则为 C(m-1,n+m-1)。
//然后如果第一步向右，则若一个方案从起点到最后一次经过 y=x这条线的那个点的整个路径都沿y=x这条直线翻转，剩余到终点 (n,m)的路径不进行变动，则正好对应唯一一种第一步向上走的方案。而这种情况的方案数则为 Cn?1n+m?1。
//所以求不经过，答案则是 【全集】C(m,n+m)-【补集】2*C(m-1,n+m-1)
//那么我们怎么转化成不穿过呢？
//观察发现第一步向上，则定然不符合要求需要被删掉；
//而第一步向右，满足要求的所有方案，因为无法经过 y=x这条直线，所以它们被一条无形的线 y=x-1禁锢着，只要越过这条线就会碰触到 y=x。
//所以 [ 不经过 ] 情况下的询问 (n,m)正好对应着 [ 不穿过 ] 情况下的询问 (n-1,m)所以最终答案是 【全集】C(m,n+m+1)【补集】2*C(m-1,n+m)
//代码：(有高精度，所以长)
#include<cstdio>
#include<cstring>
#include<algorithm>

using namespace std;

const int maxn = 10009;
const int maxpn = 1500;

int N, M;
int p[maxpn], pn = 0;
int a[2][maxpn];
bool check[maxn];

void init() {
	scanf("%d%d", &N, &M);
	memset(check, 0, sizeof check);
	for(int i = 2, lim = N + M; i <= lim; i++) {
		if(!check[i]) p[pn++] = i;
		for(int j = 0; j < pn && i * p[j] <= lim; j++) {
			check[i * p[j]] = true;
			if(i % p[j] == 0) break;
		}
	}
	memset(a, 0, sizeof a);
	for(int i = N + 2; i <= N + M; i++)
		for(int j = 0, t = i; j < pn && t >= p[j]; j++)
			for(; t % p[j] == 0; a[0][j]++, a[1][j]++, t /= p[j]);
	for(int t = N + 1, j = 0; j < pn && t >= p[j]; j++)
		for(; t % p[j] == 0; a[0][j]++, t /= p[j]);
	for(int i = 2; i < M; i++)
		for(int j = 0, t = i; j < pn && t >= p[j]; j++)
			for(; t % p[j] == 0; a[0][j]--, a[1][j]--, t /= p[j]);
	for(int t = M, j = 0; j < pn && t >= p[j]; j++)
		for(; t % p[j] == 0; a[0][j]--, t /= p[j]);
}
struct Int {
	static const int base = 10000;
	static const int maxn = 1000;
	static const int width = 4;
	int s[maxn], n;

	Int() : n(0) {
		memset(s, 0, sizeof s);
	}

	Int operator = (int num) {
		n = 0;
		for(; num; num /= base) s[n++] = num % base;
		return *this;
	}

	Int(int x) {
		*this = x;
	}

	Int operator = (const Int &o) {
		n = o.n;
		memcpy(s, o.s, sizeof(int) * n);
		return *this;
	}

	void write() {
		int buf[width];
		for(int i = n; i--; ) {
			int t = s[i], c = 0;
			for(; t; t /= 10) buf[c++] = t % 10;
			if(i + 1 != n)
				for(int j = width - c; j; j--) putchar('0');
			while(c--) putchar(buf[c] + '0');
		}
		puts("");
	}

	Int operator + (const Int &o) const {
		Int res;
		for(int i = 0, g = 0; ; i++) {
			if(!g && i >= o.n && i >= n) break;
			int x = g + (i < n ? s[n] : 0) + (i < o.n ? o.s[o.n] : 0);
			res.s[res.n++] += x / base;
			g = x % base;
		}
		return res;
	}

	Int operator += (const Int &o) {
		return (*this = *this + o);
	}

	Int operator * (const Int &o) const {
		Int ret;
		ret.n = o.n + n - 1;
		for(int i = 0; i < n; i++)
			for(int j = 0; j < o.n; j++) {
				int t = s[i] * o.s[j];
				ret.s[i + j] += t % base;
				ret.s[i + j + 1] += t / base;
			}
		for(int i = 0; i < ret.n; i++) if(ret.s[i] >= base) {
				ret.s[i + 1] += ret.s[i] / base;
				ret.s[i] %= base;
			}
		for(int &i = ret.n; ret.s[i]; i++) {
			ret.s[i + 1] += ret.s[i] / base;
			ret.s[i] %= base;
		}
		return ret;
	}

	Int operator *= (const Int &o) {
		return (*this = *this * o);
	}

	Int operator - (const Int &o) const {
		Int ret = *this;
		for(int i = ret.n; --i; ) {
			ret.s[i]--;
			ret.s[i - 1] += base;
		}
		for(int i = 0; i < o.n; i++)
			if((ret.s[i] -= o.s[i]) >= base)
				ret.s[i + 1]++, ret.s[i] -= base;
		if(!ret.s[n - 1]) ret.n--;
		return ret;
	}

};

Int power(int p, int a) {
	Int ret = 1, _p = p;
	for(; a; _p *= _p, a >>= 1) if(a & 1) ret *= _p;
	return ret;
}

int main() {

	init();
	Int ans = 1, t = 1;
	for(int i = 0; i < pn; i++)
		ans *= power(p[i], a[0][i]), t *= power(p[i], a[1][i]);
	(ans - t).write();
	return 0;
}
//另一种解释：
//(0,0)->(n,m)方案数为C(n,n+m), 然后减去不合法的方案.
//作(n,m)关于y=x+1的对称点(m-1,n+1), 则(0,0)->(m-1,n+1)的任意一条路径都对应(0,0)->(n,m)的一条不合法路径(y>x).
//所以答案就是C(n,n+m) - C(n+1,n+m).高精度算就OK了
//更短的代码:
/**************************************************************
    Problem: 3907
    User: Tunix
    Language: C++
    Result: Accepted
    Time:84 ms
    Memory:944 kb
****************************************************************/

#include<cstdio>
#include<cstring>

typedef long long LL;

const int N=10001;
const LL mod=100000000;

int tot=0,x[N],p[N],v[N]= {0};
LL a[1000],b[1000];

LL pow(LL x,int p) {
	LL t=1;
	for (; p; p>>=1,x*=x) if (p&1) t*=x;
	return t;
}

void mul(LL a[],LL y) {
	LL x=0,&l=a[0];
	for (int i=1; i<=l; i++) {
		a[i]=a[i]*y+x;
		x=a[i]/mod;
		a[i]%=mod;
	}
	while (x) a[++l]=x%mod,x/=mod;
}

void dec(LL a[],LL b[]) {
	LL &l=a[0];
	for (int i=1; i<=l; i++) {
		if (a[i]<b[i]) a[i+1]--,a[i]+=mod;
		a[i]-=b[i];
	}
	while (!a[l]) l--;
}

void getc(LL a[],int n,int m) {
	memset(x,0,sizeof x);
	for (int i=2; i<=n; i++) x[i]++;
	for (int i=2; i<=m; i++) x[i]--;
	for (int i=2; i<=n-m; i++) x[i]--;
	for (int i=n; i>=2; i--)
		if (!v[i]) mul(a,pow(i,x[i]));
		else x[v[i]]+=x[i],x[i/v[i]]+=x[i];
}

void print(LL a[]) {
	int l=a[0];
	printf("%lld",a[l]);
	for (int i=l-1; i>=1; i--) printf("%08lld",a[i]);
	printf("\n");
}

int main() {
	int n,m;
	scanf("%d%d",&n,&m);
	for (int i=2; i<=n+m; i++) {
		if (!v[i]) p[++tot]=i;
		for (int j=1,k; j<=tot,(k=p[j]*i)<=n+m; j++) {
			v[k]=p[j];
			if (i%p[j]==0) break;
		}
	}
	a[0]=a[1]=b[0]=b[1]=1;
	getc(a,n+m,n);
	getc(b,n+m,n+1);
	dec(a,b);
	print(a);
	return 0;
}

//结尾有彩蛋！
//n==m时答案是卡特兰数！ 
