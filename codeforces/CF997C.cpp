#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
/*
	n	n
ans=¦²  ¦²C(i,n)*C(j,n)*((-1)^(i+j+1))*f(i,j)
   i=0 j=0,i+j>0
f(i,j) -> the number of colorings, where first i rows and first j columns are onecolored.

f(k,0)=f(0,k)=(3^k)*3^(n*(n-k))
f(i,j)=3*3^((n-i)(n-j))

https://codeforces.com/blog/entry/60357 -> 997C
*/
int n;ll fac[1000005],inv[1000005];
ll mo(ll x){return x>=mod?x-mod:x;}
ll calc(ll x){return x<0?x+mod:x;}
ll Q_P(int x,int y){
	ll ret=1;x=calc(x),x=mo(x);
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
ll C(int n,int m){
	return (ll)fac[n]*inv[m]%mod*inv[n-m]%mod;
}
ll ans,Ans,tmp=1;
int main(){
	n=read(),fac[0]=1;
	for(ll i=1;i<=n;i++)fac[i]=fac[i-1]*i%mod;
	inv[n]=Q_P(fac[n],mod-2);
	for(ll i=n;i>=1;i--)inv[i-1]=inv[i]*i%mod;
	for(int i=1;i<=n;i++){
		ans=(ans+((i&1)?1LL:-1LL)*C(n,i)%mod*Q_P(3,((ll)n*(n-i)+i)%(mod-1))%mod)%mod;
	}
	for(int i=0;i<n;tmp=tmp*3LL%mod,i++){
		Ans=(Ans+((i&1)?1LL:-1LL)*C(n,i)%mod*((Q_P(1+mod-tmp,n)-Q_P(mod-tmp,n)+mod)%mod)%mod)%mod;
	}
	ans=(ans*2LL)%mod,Ans=(Ans*3LL)%mod;
	printf("%lld\n", (Ans+ans+mod+mod)%mod);
	return 0;
}
