#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cmath>
#include<vector>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int prime[100005],pcnt,cas;
bool no_prime[100005];
ll mod,n,Phi;
void init(){
	for(int i=2;i<=100000;i++){
		if(!no_prime[i])prime[++pcnt]=i;
		for(int j=1;j<=pcnt&&i*prime[j]<=100000;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0)break;
		}
	}
}
ll mul(ll x,ll y){
	ll ret=0;x%=mod;
	for(;y;y>>=1,x=(x+x)%mod)
		if(y&1)ret=(ret+x)%mod;
	return ret;
}
ll Q_P(ll x,ll y){
	ll ret=1;x%=mod;
	for(;y;y>>=1,x=mul(x,x))
		if(y&1)ret=mul(ret,x);
	return ret;
}
ll gcd(ll x,ll y){return y==0?x:gcd(y,x%y);}
ll phi(ll x){
	ll ret=x;
	for(int i=1;prime[i]*prime[i]<=x;i++){
		if(x%prime[i]==0)ret=ret*(prime[i]-1)/prime[i];
		while(x%prime[i]==0)x/=prime[i];
	}
	return x==1?ret:ret*(x-1)/x;
}
vector<ll> v;
void solve(){
	v.clear();
	for(ll i=1;i*i<=Phi;i++)if(Phi%i==0)
		v.push_back(i),v.push_back(Phi/i);
	sort(v.begin(),v.end());
	for(int i=0;i<(signed)v.size();i++){
		if(Q_P(10,v[i])==1){printf("%lld\n", v[i]);return;}
	}
	puts("0");
}
int main(){
//	freopen("test.in","r",stdin);
	for(init();scanf("%lld", &n)&&n;){
		printf("Case %d: ", ++cas);
		mod=n/gcd(n,8LL);
		if(gcd(mod*9,10)!=1){puts("0");continue;}
		Phi=phi(mod)*((mod%3)?6:9);mod*=9;
		solve();
	}
	return 0;
}
