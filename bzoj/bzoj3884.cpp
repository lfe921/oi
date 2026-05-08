//https://blog.csdn.net/sinat_27410769/article/details/46754209
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int phi(int x){
	int ans=x;
	for(int i=2;i*i<=x;i++)if(x%i==0){
		ans-=ans/i;while(x%i==0)x/=i;
	}
	return x==1?ans:ans-ans/x;
}
ll Q_P(ll x,ll y,ll mod){
	ll ret=1;
	for(;y;y>>=1,x=(x*x)%mod)
		if(y&1)ret=(ret*x)%mod;
	return ret;
}
ll f(int x){
	if(x==1)return 0;int PHI=phi(x);
	return Q_P(2,f(PHI)+PHI,x);
}
int main(){
//	freopen("test.in","r",stdin);
	for(int T=read();T--;){
		int n=read();printf("%lld\n", f(n));
	}
	return 0;
}
