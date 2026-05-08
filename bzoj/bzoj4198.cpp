#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read() {
	ll x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,k,Ans;ll ans;
struct node{
	ll val;ll dep;
	node(const ll &Val=0,const ll &Dep=0):val(Val),dep(Dep) {}
	inline bool operator < (const node &B) const {return val==B.val?dep>B.dep:val>B.val;}
}tmp;
#include<queue>
priority_queue<node> q;
int main() {
	n=read(),k=read();
	for(ll i=1,x;i<=n;i++)
		x=read(),q.push(node(x,1));
	ll left=(n-1)%(k-1);
	if(left)left=k-1-left,n+=left;
	for(ll i=1;i<=left;i++)q.push(node(0,1));
	for(;n>1;n-=(k-1)){
		ll mxdep=0;ll sum=0;
		for(ll i=1;i<=k;i++){
			tmp=q.top(),q.pop();
			sum+=tmp.val,mxdep=max(mxdep,tmp.dep);
		}
		q.push(node(sum,mxdep+1));
		ans+=sum,Ans=max(Ans,mxdep);
	}
	printf("%lld\n%lld\n", ans, Ans);
	return 0;
}
