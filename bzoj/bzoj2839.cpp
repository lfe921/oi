#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace Permutation_And_Combination{
	#define mod 1000000007
	int n,k,F[1000005],I[1000005];ll ans;
	int Q_P(ll x,int y){ll r=1;for(;y;y>>=1,x=x*x%mod)if(y&1)r=r*x%mod;return r;};
	int init(){n=read(),k=read(),F[0]=1;for(int i=1;i<=n;i++)F[i]=1LL*F[i-1]*i%mod;
	I[n]=Q_P(F[n],mod-2);for(int i=n;i>=1;i--)I[i-1]=1LL*I[i]*i%mod;return 0;}
	int C(int n,int m){return n<m?0:1LL*F[n]*I[m]%mod*I[n-m]%mod;}int Init=init();
}
using namespace Permutation_And_Combination;
int main(){
	for(int i=n-k,N=n-k,_2=2;i>=0;i--,_2=1LL*_2*_2%mod)
		ans=(ans+((i&1)?-1LL:1LL)*C(N,i)*(_2-1)%mod)%mod;
		//2^(2^i)=2^(2^(i-1)) * 2^(2^(i-1))
	printf("%lld\n", (ans*C(n,k)%mod+mod)%mod);
	return 0;
}
