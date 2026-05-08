#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	#define get getchar
//	inline char get(){
//		static char C[10000000],*l=C,*r=C;
//		return l==r&&(r=(l=C)+fread(C,1,10000000,stdin),l==r)?EOF:*l++;
//	}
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
int n,k;ll a[100005];
namespace K_1{
	ll ans;
	void solve(){
		for(int j=1;j<=63;j++){
			int num=0;
			for(int i=1;i<=n;i++)
				if(a[i]&(1LL<<j)){num=1;break;}
			if(num)ans+=(1LL<<(j-1));
		}
		int num=0;
		for(int i=1;i<=n;i++)
			if(a[i]&(1LL))num=1;
		printf("%lld", ans);
		if(num)puts(".5");
	}
}
#define Int __int128
namespace K_2{
	Int ans;
	int po[70],top;
	void solve(){
		for(int j=0;j<=32;j++){
			for(int i=1;i<=n;i++)
				if(a[i]&((Int)1<<j)){po[++top]=j;break;}
		}
		for(int i=1;i<=top;i++)for(int j=1;j<=top;j++){
			bool flag=0;for(int p=1;p<=n;p++)
				if(((a[p]&((Int)1<<po[i]))?1:0)^((a[p]&((Int)1<<po[j]))?1:0))
					{flag=1;break;}
			if(flag)ans+=((Int)1<<(po[i]+po[j]));
			else ans+=((Int)1<<(po[i]+po[j]+1));
		}
		ans>>=(Int)1;printf("%lld", (ll)(ans>>(Int)1));
		if(ans&(Int)1)puts(".5");
	}
}
namespace K_3{
	Int ans;
	int cnt,xxj[25],xxj_1[25];
	Int q_P(Int x,int y){
		Int R=1;for(;y;y>>=1,x=x*x)if(y&1)R=R*x;return R;
	}
	void dfs(int dep,int now){
		if(dep>cnt){ans+=q_P(now,k);return;}
		dfs(dep+1,now),dfs(dep+1,now^xxj_1[dep]);
	}
	void solve(){
		for(int i=1;i<=n;i++){
			for(int j=21;j>=0;j--)if(a[i]&(1<<j)){
				if(!xxj[j]){xxj[j]=a[i];break;}
				a[i]^=xxj[j];
			}
		}
		for(int i=0;i<=21;i++)if(xxj[i])xxj_1[++cnt]=xxj[i];
		dfs(1,0);
		printf("%lld", (ll)(ans/((Int)1<<(Int)cnt)));
		if(ans%((Int)1<<(Int)cnt))puts(".5");
	}
}
int main(){
//	freopen("data.in","r",stdin);
	read(n),read(k);
	for(int i=1;i<=n;i++)read(a[i]);
	if(k==1){K_1::solve();return 0;}
	if(k==2){K_2::solve();return 0;}
	if(k>=3){K_3::solve();return 0;}
	return 0;
}
