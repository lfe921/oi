#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace Algorithm{
	bool small(ll x,ll y,ll z){
		return (long double)x*(long double)y<z;
	}
	bool big__(ll x,ll y,ll z){
		return (long double)x*(long double)y>z;
	}
	ll _sqrt(ll x){
		ll y=sqrt((long double)x);
		while(y*y<x)y++;while(y*y>x)y--;
		return y;
	}
	bool no_sqr(ll x){
		ll y=_sqrt(x);return y*y<x;
	}
}
using namespace Algorithm;
const ll N=1000000000000000000LL;
ll n,a[10000005],tmp;int top,T;
void init(){
	for(ll i=2;i<=1000000;i++){
		for(ll j=i*i;small(j,i,N);j=j*i){
			if(no_sqr(j*i))a[++top]=j*i;
		}
	}
	sort(a+1,a+1+top);
	top=unique(a+1,a+1+top)-a-1;
}
int main(){
	for(init(),T=read();T--;){
		n=read();//考虑预处理不满足条件的数. 
		tmp=upper_bound(a+1,a+1+top,n)-a-1;
		printf("%lld\n", n-_sqrt(n)-tmp);
	}
	return 0;
}
