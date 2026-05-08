#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
//	#define get getchar
	inline char get(){
		static char C[10000000],*l=C,*r=C;
		return l==r&&(r=(l=C)+fread(C,1,10000000,stdin),l==r)?EOF:*l++;
	}
	template<typename Ty> inline void read(Ty &x) {
		x=0;int f=0;char ch=get();for(;ch<48||ch>57;ch=get())f|=ch=='-';
		for(;ch>47&&ch<58;ch=get())x=(x<<1LL)+(x<<3LL)+ch-'0';x=f?-x:x;
	}
	inline void print(int x){
		static int A[12];int Top=0;
		if(x==0){puts("0");return;}
		for(;x;x/=10)A[++Top]=x%10;
		for(;Top;putchar(A[Top--]+'0'));putchar(10);
	}
	int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
	int exgcd(int a,int b,int &x,int &y){
		if(b==0){x=1;y=0;return a;}int ret=exgcd(b,a%b,y,x);y-=a/b*x;return ret;
	}
	#define mod 1000000007
	#define inf 0x3f3f3f3f
	ll Q_P(ll x,int y){
		ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;
	}
	ll Mul(ll x,ll y){return x*y%mod;}
	ll Div(ll x,ll y){return x*Q_P(y,mod-2)%mod;}
	template<typename Ty> inline int Add(Ty x,Ty y){x+=y;return x<mod?x:x-mod;}
	template<typename Ty> inline int Del(Ty x,Ty y){x-=y;return x<0?x+mod:x;}
	template<typename Ty> inline void Inc(Ty &x,Ty y){x+=y;x=x<mod?x:x-mod;}
	template<typename Ty> inline void Dec(Ty &x,Ty y){x-=y;x=x<0?x+mod:x;}
	#define pii pair<int,int> 
	#define MP make_pair
	#define fi first
	#define se second
	template<typename Ty> inline void updmax(Ty &x,Ty y){x=x>y?x:y;}
	template<typename Ty> inline void updmin(Ty &x,Ty y){x=x<y?x:y;}
	template<typename Ty> inline int Max(Ty x,Ty y){return x>y?x:y;}
	template<typename Ty> inline int Min(Ty x,Ty y){return x<y?x:y;}
	template<typename Ty> inline bool chkmax(Ty &x,Ty y){return x<y?x=y,1:0;}
	template<typename Ty> inline bool chkmin(Ty &x,Ty y){return x>y?x=y,1:0;}
}
using namespace Super;
const int inv2=500000004;
const int inv6=166666668;
int C2(int x){x=x+2-1;return Mul(Mul(x,x-1),inv2);}
int C3(int x){x=x+3-1;return Mul(Mul(Mul(x,x-1),x-2),inv6);}
int n,f[5005],g[5005];
int main(){
	read(n),f[1]=1;
	for(int i=1;i<n;i++){
		Inc(f[i+1],f[i]);
		for(int j=1;j<i&&i+j<n;j++)	
			Inc(f[i+j+1],(int)Mul(f[i],f[j]));
		if((i<<1|1)<=n)Inc(f[i<<1|1],C2(f[i]));
		if(i*3+1<=n)Inc(f[i*3+1],C3(f[i]));
		for(int j=1;j<i&&(i<<1|1)+j<=n;j++)
			Inc(f[(i<<1|1)+j],(int)Mul(C2(f[i]),f[j]));
		for(int j=1;j<i&&(j<<1|1)+i<=n;j++)
			Inc(f[(j<<1|1)+i],(int)Mul(C2(f[j]),f[i]));
		for(int j=1,u=(i-1)<<1;j<u&&i+j<n;j++)
			Inc(f[i+j+1],(int)Mul(f[i],g[j]));
		for(int j=1;j<i&&i+j<n;j++)
			Inc(g[i+j],(int)Mul(f[i],f[j]));
	}
	printf("%d\n", f[n]);
	return 0;
}
