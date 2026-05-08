//https://www.cnblogs.com/zjp-shadow/p/9096357.html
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
	#define mod 998244353
	#define inf 0x3f3f3f3f
	int Q_P(ll x,int y){
		ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;
	}
	int Mul(ll x,ll y){return x*y%mod;}
	int Div(ll x,ll y){return x*Q_P(y,mod-2)%mod;}
	template<typename Ty> inline int Add(Ty x,Ty y){x+=y;return x<mod?x:x-mod;}
	template<typename Ty> inline int Del(Ty x,Ty y){x-=y;return x<0?x+mod:x;}
	template<typename Ty> inline void Inc(Ty &x,Ty y){x+=y;x=x<mod?x:x-mod;}
	template<typename Ty> inline void Dec(Ty &x,Ty y){x-=y;x=x<0?x+mod:x;}
	template<typename Ty> inline void updmax(Ty &x,Ty y){x=x>y?x:y;}
	template<typename Ty> inline void updmin(Ty &x,Ty y){x=x<y?x:y;}
	template<typename Ty> inline int Max(Ty x,Ty y){return x>y?x:y;}
	template<typename Ty> inline int Min(Ty x,Ty y){return x<y?x:y;}
	template<typename Ty> inline bool chkmax(Ty &x,Ty y){return x<y?x=y,1:0;}
	template<typename Ty> inline bool chkmin(Ty &x,Ty y){return x>y?x=y,1:0;}
}
using namespace Super;
int n,S,m,around[25],bitcnt[1048576];
int f[1048576],chosen[1048576];
const int fac[25]={1,1,2,6,24,120,720,5040,40320,362880,3628800,39916800,479001600,237554682,331032489,972509923,586493473,986189864,781263551,868586527,401576539};
const int inv[25]={1,1,499122177,166374059,291154603,856826403,641926577,376916469,421456191,712324701,370705776,305948985,275056837,405098354,314148269,154042465,945481735,407938109,632701444,33300076,400962745};
int P(int n,int m){return m>n?0:1LL*fac[n]*inv[n-m]%mod;}
int main(){
	read(n),read(m),f[0]=1,S=1<<n;
	for(int i=1,u,v;i<=m;i++){
		read(u),u--,read(v),v--;
		around[u+1]|=1<<v,around[v+1]|=1<<u;
	}
	for(int i=1;i<=n;i++)around[i]|=1<<(i-1);
	for(int s=1;s<S;s++)bitcnt[s]=bitcnt[s>>1]+(s&1);
	for(int s=0;s<S;s++)if(f[s]){
		for(int i=1,tos;i<=n;i++)if(!(s&(1<<(i-1)))){
			tos=s|around[i];if(chkmax(chosen[tos],chosen[s]+1))f[tos]=0;
			if(chosen[tos]==chosen[s]+1)
				Inc(f[tos],Mul(f[s],P(n-bitcnt[s]-1,bitcnt[around[i]^(around[i]&s)]-1)));
		}
	}
	printf("%d\n", Mul(f[S-1],inv[n]));
	return 0;
}
