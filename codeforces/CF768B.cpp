#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,ql,qr,len=1;
ll query(ll l,ll r,ll v){
	if(v==0||ql>r||qr<l)return 0;if(v==1)return 1;ll mid=(l+r)>>1;
	return query(l,mid-1,v/2)+query(mid,mid,v%2)+query(mid+1,r,v/2);
}
int main(){
	n=read(),ql=read(),qr=read();
	for(ll x=n;x>1;x>>=1)len=len<<1|1;
	printf("%lld\n", query(1,len,n));
	return 0;
}
