//https://blog.csdn.net/qq_33229466/article/details/80751879
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace INIT{
	ll mul(ll x,ll y,ll mod){
		ll ret=0;x%=mod,y%=mod;
		for(;y;y>>=1LL,x<<=1LL,x=x>=mod?x-mod:x)
			if(y&1)ret+=x,ret=ret>=mod?ret-mod:ret;
		return ret;
	}
	ll Q_P(ll x,ll y,ll mod){
		ll ret=1;x%=mod;
		for(;y;y>>=1LL,x=mul(x,x,mod))
			if(y&1)ret=mul(ret,x,mod);
		return ret;
	}
	ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
	namespace M_R{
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
	namespace P_Rho{
		ll zyz[110];int cnt;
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
	int Init(){srand(19260817);return 0;}
	int _init=Init(),top;ll a[105],b[105];
	void get(ll n){
		using namespace P_Rho;if(n==1)a[1]=b[1]=top=1;
		else {
			cnt=top=0,pr(n),sort(zyz+1,zyz+1+cnt);
			for(int i=1;i<=cnt;i++)
				zyz[i]==zyz[i-1]?b[top]++:(a[++top]=zyz[i],b[top]=1);
		}
	}
}
using namespace INIT;
ll n,k,p,ans;
ll Q_P(ll x,ll y){ll R=1;for(;y;y>>=1,x=x*x%p)if(y&1)R=R*x%p;return R;}
ll G(ll d){d=(n/d+1)/2;return Q_P(k,d);}
ll H(ll d){d=n/d;return ((d&1)?d:d/2)%p;}
void dfs(int dep,ll d,ll p_mul){//这里d枚举的是n/d
	if(dep>top){
		if(((d&1)==0)&&((n/d)&1))return;
		ans=(ans+G(d)*H(d)%p*(p_mul%p)%p)%p;
		return;
	}
	dfs(dep+1,d,p_mul),p_mul=(p_mul*((p+1-a[dep])%p))%p;
	for(int i=1;i<=b[dep];i++)d*=a[dep],dfs(dep+1,d,p_mul);
}
int main(){
	for(int T=read();T--;ans=0){
		n=read(),k=read(),p=read(),k%=p,get(n);
		dfs(1,1,1),printf("%lld\n", (ans+p)%p);
	}
	return 0;
}
