#include<bits/stdc++.h>
using namespace std;
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	#define get getchar
	//inline char get(){
	//	static char C[100000000],*l=C,*r=C;
	//	return l==r&&(r=(l=C)+fread(C,1,100000000,stdin),l==r)?EOF:*l++;
	//}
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
	ll Div(ll x,ll y){return x*Q_P(y,mod-2)%mod;}
	template<typename Ty> inline int Add(Ty x,Ty y){x+=y;return x<mod?x:x-mod;}
	template<typename Ty> inline int Del(Ty x,Ty y){x-=y;return x<0?x+mod:x;}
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
int n,k,Q,a[200005],po,ans;
int all[200005],ned[200005],now[200005];
int main(){
	read(n),read(k),read(Q),ans=po=n;
	for(int i=1;i<=n;i++)read(a[i]),all[++a[i]]++;
	for(int i=1,x,y;i<=Q;i++){
		read(x),read(y),ned[++x]=y;
		if(y>all[x])return puts("impossible"),0;
	}
	for(int i=1;i<=k;i++)now[i]=all[i];
	for(;;--now[a[po--]])if(now[a[po]]==ned[a[po]])break;
	for(int l=1,r=po;l<=n&&r<=n;now[a[++r]]++,l++){
		for(;now[a[l]]>ned[a[l]];)--now[a[l++]];
		updmin(ans,r-l+1);
		for(now[a[l]]--;r<n&&a[r+1]!=a[l];)now[a[++r]]++;
	}
	printf("%d\n", ans);
	return 0;
}
