#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	#include<sys/mman.h>
	struct IObuf{
		char *buf;
		IObuf():buf((char*)mmap(0,1<<28,PROT_READ,MAP_PRIVATE,fileno(stdin),0)){}
		operator int() {int ret=0,flag=0;while(*buf<48)if(*buf++==45)flag=1;while(*buf>32)ret=ret*10+*buf++-48;return flag?-ret:ret;}
	}read;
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
	ll Q_P(ll x,int y){
		ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;
	}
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
}
using namespace Super;
int n,S,a[1<<20],f[1<<20],g[1<<20],ans;
signed main(){
	n=read,S=1<<n,g[0]=1;
	for(int i=0,x;i<n;i++)
		x=read,a[1<<i]=x,f[1<<i]=1;
	for(int s=0;s<S;s++)
		a[s]=a[s^(s&-s)]+a[s&-s];
	for(int s=0;s<S;s++){
		if(a[s]>0){
			for(int _=(S-1)^s;_;_-=_&-_)
				Inc(f[s|(_&-_)],f[s]);
		}
		else {
			for(int _=s;_;_-=_&-_)
				Inc(g[s],g[s^(_&-_)]);
		}
	}
	for(int s=0;s<S;s++)
		Inc(ans,Del((int)(1LL*a[s]*f[s]%mod*g[(S-1)^s]%mod),0));
	printf("%d\n", ans);
	return 0;
}
