#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll Q_P(ll x,int y){ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;}
int n,m,l,b[200005];
int main(){
	n=read(),m=read(),l=read();
	for(int i=1;i<=m;i++)b[i]=read();
	ll ans=Q_P(l,n-(b[m]<<1)),tmp;
	for(int i=1;i<=m;i++){
		tmp=Q_P(l,b[i]-b[i-1]);
		ans=ans*(tmp*tmp%mod-tmp*(tmp-1)/2%mod)%mod;
		//用这一段所有的状态数减去会被算两次的状态数 
	}
	printf("%lld\n", ans<0?ans+mod:ans);
	return 0;
}
