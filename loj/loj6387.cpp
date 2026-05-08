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
int T,n,f[1000005],q[1000005],top;
char s[1000005];
bool vis[1000005];
void manacher(){
	n=strlen(s+1),s[0]='@',s[n+1]='#';
	for(int i=1;i<=n;i++)f[i]=0,vis[i]=0;
	for(int mx=0,po=0,i=1;i<=n;i++){
		if(i<=mx)f[i]=min(mx-i,f[po*2-i]);
		while(s[i-f[i]]==s[i+f[i]])f[i]++;
		if(i+f[i]>mx)mx=i+f[i],po=i;
	}
}
int main(){
	for(read(T);T--;putchar('\n')){
		scanf("%s", s+1),manacher(),top=0;
		vis[n]=1;for(int i=n;i>=1;i--)
			if(i+f[i]-1==n||(vis[i+f[i]-1]&&f[i]==i))q[++top]=i,vis[i]=1;
		for(int i=top;i>=1;i--)printf("%d ", q[i]);
	}
	return 0;
}
