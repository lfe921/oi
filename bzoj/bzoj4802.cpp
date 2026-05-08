#include<bits/stdc++.h>
#define ll long long
#define wxh 1000000007
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
//--------big-int--------//
ll mul(ll x,ll y,ll mod){
	ll ret=0;x%=mod,y%=mod;
	for(;y;y>>=1LL){
		if(y&1){ret+=x;if(ret>=mod)ret-=mod;}
		x<<=1LL;if(x>=mod)x-=mod;
	}
	return ret;
}
ll Q_P(ll x,ll y,ll mod){
	ll ret=1;x%=mod;
	for(;y;y>>=1LL,x=mul(x,x,mod))
		if(y&1)ret=mul(ret,x,mod);
	return ret;
}
ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
//--------big-int--------//
namespace M_R{//Miller-Rabin
	const int pcnt=13;
	const int prime[14]={0,2,3,5,7,11,13,17,19,23,29,31,37,41};
	bool check(ll Prime,ll P,int times,ll n){
		ll p=Q_P(Prime,P,n);
		if(p==1)return 0;
		for(int i=0;i<times;i++){
			if(p==n-1||p==1)return 0;
			p=mul(p,p,n);
		}
		return 1;
	}
	bool mr(ll n){
		for(int i=1;i<=pcnt;i++){
			if(n==prime[i])return 1;
			if(n%prime[i]==0)return 0;
		}
		ll p=n-1;int times=0;
		for(;!(p&1);p>>=1)times++;
		for(int i=1;i<=pcnt;i++)
			if(check(prime[i],p,times,n))return 0;
		return 1;
	}
}
namespace P_Rho{//Pollard-Rho
	ll zyz[110];//质因子.  
	int cnt;//质因子个数. 
	void pr(ll n){
		if(M_R::mr(n)){zyz[++cnt]=n;return;}
		for(ll a,b,c,del;;){
			c=rand()%n,a=b=rand()%n;
			b=(mul(b,b,n)+c)%n;
			for(;a!=b;){
				del=gcd(abs(a-b),n);
				if(del>1&&del<n){
					pr(del);pr(n/del);
					return;
				}
				a=(mul(a,a,n)+c)%n;
				b=(mul(b,b,n)+c)%n;
				b=(mul(b,b,n)+c)%n;
			}
		}
	} 
}
int main(){
//	freopen("test.in","r",stdin);
	srand(19260817);
	ll n=read();
	if(n==1)return puts("1"),0;
	P_Rho::cnt=0;
	P_Rho::pr(n);
	using namespace P_Rho;
	sort(zyz+1,zyz+1+cnt);
	ll ans=zyz[1]-1;
	for(int i=2;i<=cnt;i++){
		if(zyz[i]!=zyz[i-1])ans*=(zyz[i]-1);
		else ans*=zyz[i];
	}
	printf("%lld\n", ans);
	return 0;
}
