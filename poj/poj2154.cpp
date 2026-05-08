//https://blog.csdn.net/acdreamers/article/details/8656247
/*
置换只有旋转一种方式，那么共有n个置换. 
基本知识：环的个数为gcd(n , i) , 长度L=n / gcd(n , i)   其中 i 为转的位子数. 
由polya:  
普通求法:(1/n) * ∑n^( gcd(n,i) )  0<=i<n  复杂度过高. 
优化:枚举环的长度L 
枚举优化: L可以从1取到sqrt(n) ,因为L|n , n/L | n 
对于每个L,我们再看有几个i满足条件. 
n/L = gcd(n , i)  
那么令 a=n/L = gcd(n , i) , 再设i = at 
那么当且仅当gcd(L,t)=1时候，才有gcd(n,i) = a 
显然满足条件的i的个数就是t的个数也就是phi(L) 
那么最后统计一下就是 ∑(phi(L) * N^(L-1) ) % p  (L即枚举值) 
*/
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cmath>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int pcnt,n,mod,ans,prime[500005];
bool no_prime[1000005];
int Q_P(int x,int y){
	int ret=1;x%=mod;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
int phi(int n) {
	int ans=n;
	for(int i=1; prime[i]<=sqrt(n); i++)
		if(n%prime[i]==0) {
			ans=(ans-ans/prime[i]);
			while(n%prime[i]==0)n/=prime[i];
		}
	if(n!=1)ans=(ans-ans/n);
	return ans%mod;
}
void init() {
	for(int i=2; i<=1000000; i++) {
		if(!no_prime[i])prime[++pcnt]=i;
		for(int j=1; j<=pcnt&&prime[j]*i<=1000000; j++) {
			no_prime[prime[j]*i]=1;
			if(i%prime[j]==0)break;
		}
	}
}
int main() {
	init();
	for(int T=read();T--;){
		n=read(),mod=read(),ans=0;int i;
		for(i=1;i*i<n;i++)if(n%i==0){
			ans=(ans+phi(i)*Q_P(n,n/i-1)+phi(n/i)*Q_P(n,i-1))%mod;
		}
		if(i*i==n)ans=(ans+phi(i)%mod*Q_P(n,i-1)%mod)%mod;
		printf("%d\n", ans);
	}
	return 0;
}
/*时限压得紧,过不了.  
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cmath>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll phi(ll x){
	ll ans=x;
	for(int i=2;i*i<=x;i++)if(x%i==0){
		ans-=ans/i;while(x%i==0)x/=i;
	}
	return x==1?ans:ans-ans/x;
}
int n,mod,ans;
ll Q_P(ll x,int y){
	ll ret=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
int main(){
	for(int T=read();T--;){
		n=read(),mod=read(),ans=0;int i;
		for(i=1;i*i<n;i++)if(n%i==0){
			ans=(ans+phi(i)%mod*Q_P(n,n/i-1)%mod+phi(n/i)%mod*Q_P(n,i-1)%mod)%mod;
		}
		if(i*i==n)ans=(ans+phi(i)%mod*Q_P(n,i-1)%mod)%mod;
		printf("%d\n", ans);
	}
	return 0;
}*/
