//https://www.cnblogs.com/GXZlegend/p/6999146.html
#include<bits/stdc++.h>
#define ll long long
#define N 1000010
#define mod 1000000007
using namespace std;
map<ll,ll> f;
map<ll,ll>::iterator it;
ll m=1000000,mu[N],prime[N],tot,sum[N];
bool np[N];
ll cal1(ll n) {
	if(n<=m)return sum[n];
	it=f.find(n);
	if(it!=f.end())return it->second;
	ll ans=1,i,last;
	for(i=2;i<=n;i=last+1)last=n/(n/i),ans=(ans-(last-i+1)*cal1(n/i)%mod+mod)%mod;
	return f[n]=ans;
}
ll cal2(ll n) {
	ll ans=0,i,last;
	for(i=1;i<=n;i=last+1)last=n/(n/i),ans=(ans+n/i*(last-i+1))%mod;
	return ans*ans%mod;
}
int main() {
	ll n,i,j,last,ans=0;
	mu[1]=sum[1]=1;
	for(i=2;i<=m;i++) {
		if(!np[i])mu[i]=-1,prime[++tot]=i;
		for(j=1;j<=tot&&i*prime[j]<=m;j++) {
			np[i*prime[j]]=1;
			if(i%prime[j]==0) {
				mu[i*prime[j]]=0;
				break;
			}
			else mu[i*prime[j]]=-mu[i];
		}
		sum[i]=(sum[i-1]+mu[i]+mod)%mod;
	}
	scanf("%lld", &n);
	for(i=1;i<=n;i=last+1)last=n/(n/i),ans=(ans+(cal1(last)-cal1(i-1)+mod)%mod*cal2(n/i))%mod;
	printf("%lld\n", ans);
	return 0;
}
