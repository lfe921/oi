#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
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
int n,l[300005],mn[300005][20],Q,L,R,x,len,G;
ll sum[300005][20],ans;
ll query(int a,int b){
	if(l[b]<=a)return b-a;int step=1;ll ret=b-l[b];b=l[b];
	for(int i=18;i>=0;i--)
		if(mn[b][i]>=a)ret+=sum[b][i]+(b-mn[b][i])*step,b=mn[b][i],step+=1<<i;
	return ret+(b-a)*(step+1);
}
int main(){
	read(n),l[1]=1;
	for(int i=2;i<=n;i++)read(l[i]);
	mn[n][0]=l[n],sum[n][0]=n-l[n];
	for(int i=n-1;i;i--)
		mn[i][0]=min(mn[i+1][0],l[i]),sum[i][0]=i-mn[i][0];
	for(int j=1;j<=18;j++)for(int i=1;i<=n;i++)if(mn[i][j-1]){
		mn[i][j]=mn[mn[i][j-1]][j-1];
		sum[i][j]=sum[i][j-1]+sum[mn[i][j-1]][j-1]+(mn[i][j-1]-mn[i][j])*(1<<(j-1));
	}
	for(read(Q);Q--;){
		read(L),read(R),read(x);
		ans=query(L,x)-query(R+1,x);
		len=R-L+1,G=gcd(ans%len,len);
		printf("%lld/%d\n", ans/G, len/G);
	}
	return 0;
}
