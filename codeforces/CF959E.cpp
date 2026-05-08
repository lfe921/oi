#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int main(){
	ll ans=0;
	for(ll n=read(),base=1;n>1;n-=n>>1)
		ans+=base*(n>>1),base<<=1;
	printf("%lld\n", ans);
	return 0;
}
