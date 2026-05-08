#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,k;
ll Q_P(ll x,ll y){
	ll ret=1;
	for(;y;y>>=1LL,(x*=x)%=mod)
		if(y&1)(ret*=x)%=mod;
	return ret;
}
int main(){
	n=read(),k=read();
	printf("%lld\n", Q_P(2,n*k));
	return 0;
}
