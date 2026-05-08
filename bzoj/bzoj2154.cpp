//https://www.cnblogs.com/MashiroSky/p/6366954.html
#include<bits/stdc++.h>
#define mod 20101009
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,prime[1000005],pcnt,f[10000005],sum[10000005],ans;
//f[i]:Σt*μ[t]是积性函数.  
//	  t|i 
bool no_prime[10000005];
void init(){
	sum[1]=f[1]=1;
	for(int i=2;i<=m;i++){
		if(!no_prime[i])prime[++pcnt]=i,f[i]=1-i;
		for(int j=1;j<=pcnt&&i*prime[j]<=m;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){f[i*prime[j]]=f[i];break;}
			f[i*prime[j]]=f[i]*f[prime[j]]%mod;
		}
		sum[i]=(sum[i-1]+i)%mod;
	}
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();
	if(n>m)n^=m^=n^=m;
	init();
	for(int i=1;i<=n;i++)
		ans=(ans+(long long)sum[n/i]*sum[m/i]%mod*i%mod*f[i]%mod)%mod;
	printf("%d\n", (ans+mod)%mod);
	return 0;
}
/*更优秀的写法.  
//https://www.cnblogs.com/MashiroSky/p/6366954.html
//https://www.cnblogs.com/ST-Saint/p/4617247.html
#include<bits/stdc++.h>
#define mod 20101009
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,m,prime[1000005],pcnt,f[10000005],ans,sum[10000005];
//f[i]:Σi*t*μ[t]是积性函数.  
//	  t|i 
bool no_prime[10000005];
void init(){
	sum[1]=f[1]=1;
	for(ll i=2;i<=m;i++){
		if(!no_prime[i])prime[++pcnt]=i,f[i]=(i-i*i)%mod;
		for(ll j=1;j<=pcnt&&i*prime[j]<=m;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){f[i*prime[j]]=f[i]*prime[j];break;}
			f[i*prime[j]]=f[i]*f[prime[j]]%mod;
		}
		sum[i]=(sum[i-1]+i)%mod;
	}
	for(ll i=1;i<=m;i++)(f[i]+=f[i-1])%=mod;
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read();
	if(n>m)n^=m^=n^=m;
	init();
	for(ll i=1,j;i<=n;i=j+1){
		j=min(n/(n/i),m/(m/i));
		ans=(ans+sum[n/i]*sum[m/i]%mod*(f[j]-f[i-1])%mod)%mod;
	}
	printf("%lld\n", (ans+mod)%mod);
	return 0;
}
*/
