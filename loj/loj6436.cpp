#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
	int exgcd(int a,int b,int &x,int &y){
		if(b==0){x=1;y=0;return a;}int ret=exgcd(b,a%b,y,x);y-=a/b*x;return ret;
	}
	#define mod 998244353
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
namespace NTT{
	int a1[2000005],a2[2000005],n,m;
	int rev[2000005],len;
	const int g=3;
	void NTT(int *a,bool f){
		for(int i=0;i<len;i++)
			if(i<rev[i])swap(a[i],a[rev[i]]);
		for(int i=2,now=1;i<=len;now=i,i<<=1){
			int wn=f?Q_P(g,(mod-1)/i):Q_P(Q_P(g,(mod-1)/i),mod-2);
			for(int j=0,w=1,x,y;j<len;j+=i,w=1){
				for(int k=j;k<j+now;k++,w=Mul(w,wn)){
					x=a[k],y=Mul(w,a[now+k]);
					a[k]=Add(x,y),a[now+k]=Del(x,y);
				}
			}
		}
		if(!f){
			int inv=Q_P(len,mod-2);
			for(int i=0;i<len;i++)a[i]=Mul(a[i],inv);
		}
	}
	void init(){
		int Log=0;for(len=1;len<=(n+m);len<<=1)Log++;
		for(int i=0;i<len;i++)rev[i]=(rev[i>>1]>>1)|((i&1)<<(Log-1));
	}
	void MUL(){
		init(),NTT(a1,1),NTT(a2,1);
		for(int i=0;i<len;i++)a1[i]=Mul(a1[i],a2[i]);
		NTT(a1,0);
	}
}
char s[500005];int s_len;
int main(){
	scanf("%s", s),s_len=strlen(s);
	for(int i=0;i<s_len;i++)
		NTT::a1[i]=(s[i]=='0'),NTT::a2[s_len-i-1]=(s[i]=='1');
	NTT::n=NTT::m=s_len,NTT::MUL();
	ll ans=1LL*s_len*s_len;
	for(int i=1;i<s_len;i++){
		bool flag=1;
		for(int j=i;j<=s_len;j+=i)
			(NTT::a1[s_len-1-j]||NTT::a1[s_len-1+j])?flag=0:0;
		if(flag)ans^=1LL*(s_len-i)*(s_len-i);
	}
	printf("%lld\n", ans);
	return 0;
}
