//https://www.luogu.org/problemnew/solution/CF915G
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void add(ll &x,ll y){(x+=y)%=mod;}
ll n,k,b[2000005],ans,Pow[2000005];
ll Q_P(ll x,ll y){ll ret=1;for(;y;y>>=1,x=x*x%mod)if(y&1)ret=ret*x%mod;return ret;}
int prime[200005],pcnt,mu[2000005];
bool noprime[2000005];
void init(){
	mu[1]=1,Pow[1]=1;
	for(ll i=2;i<=k;Pow[i]=Q_P(i,n),i++){
		if(!noprime[i])prime[++pcnt]=i,mu[i]=-1;
		for(ll j=1;j<=pcnt&&i*prime[j]<=k;j++){
			noprime[i*prime[j]]=1;
			if(i%prime[j]==0)break;
			mu[i*prime[j]]=-mu[i];
		}
	}
}
int main(){
	n=read(),k=read(),init();
	for(ll d=1;d<=k;d++)for(ll m=d;m<=k;m+=d)
		add(b[m],(ll)mu[d]*((Pow[m/d]-Pow[m/d-1]+mod)%mod)+mod);
//	for(ll i=1;i<=k;i++)cout<<b[i]<<" ";cout<<endl;
	for(ll i=1;i<=k;add(b[i+1],b[i]),i++)add(ans,b[i]^i);
	printf("%lld\n", ans<0?ans+mod:ans);
	return 0;
}
