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
int n,a,b,c[55],lsh[55],lxs;
int f[55][55][55][55],dp[55][55];
int main(){
	read(n),read(a),read(b);
	for(int i=1;i<=n;i++)
		read(c[i]),lsh[++lxs]=c[i];
	sort(lsh+1,lsh+1+lxs);
	lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
	for(int i=1;i<=n;i++)
		c[i]=lower_bound(lsh+1,lsh+1+lxs,c[i])-lsh;
	memset(f,0x3f,sizeof(f)),memset(dp,0x3f,sizeof(dp));
	for(int i=1;i<=n;i++){
		dp[i][i]=a;for(int p=1;p<=c[i];p++)
			for(int q=c[i];q<=lxs;q++)f[i][i][p][q]=0;
	}
	for(int len=2;len<=n;len++)
		for(int l=1,r=l+len-1;r<=n;l++,r++){
			int mn=lxs+1,mx=0;
			for(int p=l;p<=r;p++)updmin(mn,c[p]),updmax(mx,c[p]);
			dp[l][r]=a+b*(lsh[mx]-lsh[mn])*(lsh[mx]-lsh[mn]);
			for(int i=1;i<=lxs;i++)for(int j=i;j<=lxs;j++){
				for(int p=l;p<r;p++)
					updmin(f[l][r][i][j],Min(dp[l][p],f[l][p][i][j])+Min(dp[p+1][r],f[p+1][r][i][j]));
				updmin(dp[l][r],f[l][r][i][j]+a+b*(lsh[j]-lsh[i])*(lsh[j]-lsh[i]));
			}
		}
	printf("%d\n", dp[1][n]);
	return 0;
}
