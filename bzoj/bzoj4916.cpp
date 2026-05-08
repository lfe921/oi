//https://www.cnblogs.com/GXZlegend/p/6957885.html
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
#define inv2 500000004
#define inv6 166666668
using namespace std;
inline int read(){
	int x=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar());
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+ch-'0';
	return x;
}
#include<map>
map<ll,ll> mp;
map<ll,ll>::iterator it;
int phi[1000005],prime[500005],pcnt;
ll sum[1000005];
bool no_prime[1000005];
void init(){
	phi[1]=sum[1]=1;
	for(int i=2;i<=1000000;i++){
		if(!no_prime[i])prime[++pcnt]=i,phi[i]=i-1;
		for(int j=1;j<=pcnt&&i*prime[j]<=1000000;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){phi[i*prime[j]]=phi[i]*prime[j];break;}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
		sum[i]=(sum[i-1]+(ll)i*phi[i])%mod;
	}
}
ll SUM(ll l,ll r){return (l+r)*(r-l+1)%mod*inv2%mod;}
ll solve(ll n){
	if(n<=1000000)return sum[n];
	it=mp.find(n);if(it!=mp.end())return it->second;
	ll ans=n*(n+1)%mod*(n*2+1)%mod*inv6%mod;
	for(int i=2,j;i<=n;i=j+1)
		j=n/(n/i),ans=(ans-SUM(i,j)*solve(n/i)%mod+mod)%mod;
	return mp[n]=ans;
}
/*ll Q_P(ll x,ll y){
	ll ret=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}*/
int main(){
//	freopen("test.in","r",stdin);
//	printf("%lld\n%lld\n", Q_P(2,mod-2), Q_P(6,mod-2));
	init();ll n=read();puts("1");
	printf("%lld\n", solve(n));
	return 0;
}
