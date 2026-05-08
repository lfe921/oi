#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll t,n,m,p,f[100005];
ll poow(ll x,ll y) {
	ll tmp=1;
	while(y) {
		if(y&1)(tmp*=x)%=p;
		(x*=x)%=p;
		y>>=1;
	}
	return tmp;
}
ll c(ll dn,ll up) {
	if(up>dn)return 0;//终止条件
	//cout<<(f[dn]*poow(f[up],p-2)%p)%p<<endl<<poow(f[dn-up],p-2)%p<<endl;
	return (((f[dn]*poow(f[up],p-2)%p)%p)*poow(f[dn-up],p-2)%p)%p;
}
ll lucas (int n,int m) {
	if(m==0)return 1;//终止条件★★★ 
	return (c(n%p,m%p)*lucas(n/p,m/p)%p)%p;
}
int main() {
	scanf("%lld", &t);
	while(t--) {
		scanf("%lld%lld%lld", &n, &m, &p);
		f[0]=1;
		for(ll i=1; i<=n+m; i++)
			f[i]=(f[i-1]*i)%p;
		printf("%lld\n", lucas(n+m,m));
	}
	return 0;
}
