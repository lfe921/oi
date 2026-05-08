#include<bits/stdc++.h>
#define ll long long
#define M 10005
#define _ 100005
#define __ 400005
#define wxh 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,Q,a[_];ll inv[M],sum[_],x,y;
ll Q_P(ll x,ll y){
	ll ret=1;
	while(y){
		if(y&1)(ret*=x)%=wxh;
		(x*=x)%=wxh,y>>=1LL;
	}
	return ret;
}
struct seg_tree{
	int l,r;ll sum,tag;
}s[__];
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r,s[id].tag=1;
	if(l==r){
		if(r==n)s[id].sum=sum[n];
		else s[id].sum=(sum[l]*(2LL*Q_P(3,n-l-1)%wxh)%wxh);
		return;
	}
	int mid=(l+r)>>1,lid=id<<1,rid=lid|1;
	build(lid,l,mid);build(rid,mid+1,r);
	s[id].sum=(s[lid].sum+s[rid].sum)%wxh;
}
void pushdown(int id){
	if(!s[id].tag||s[id].l==s[id].r)return;
	int lid=id<<1,rid=lid|1;
	(s[lid].tag*=s[id].tag)%=wxh,(s[lid].sum*=s[id].tag)%=wxh;
	(s[rid].tag*=s[id].tag)%=wxh,(s[rid].sum*=s[id].tag)%=wxh;
	s[id].tag=1;
}
void modify(int id,int l,int r,ll val){
//	cout<<id<<" "<<s[id].l<<" "<<s[id].r<<" "<<l<<" "<<r<<" "<<val<<endl;
	if(s[id].l==l&&s[id].r==r){
		(s[id].sum*=val)%=wxh,(s[id].tag*=val)%=wxh;
		return;
	}
	pushdown(id);
	int mid=(s[id].l+s[id].r)>>1,lid=id<<1,rid=lid|1;
	if(mid>=r)modify(lid,l,r,val);
	else if(mid<l)modify(rid,l,r,val);
	else modify(lid,l,mid,val),modify(rid,mid+1,r,val);
	s[id].sum=(s[lid].sum+s[rid].sum)%wxh;
}
int main(){
	n=read(),Q=read(),sum[0]=1;
	for(int i=1;i<=n;i++)
		a[i]=read(),sum[i]=(sum[i-1]*(ll)a[i])%wxh;
	for(int i=1;i<M;i++)inv[i]=Q_P(i,wxh-2);
	for(build(1,1,n);Q--;){
		x=read(),y=read();
		modify(1,x,n,(inv[a[x]]*y)%wxh);
		a[x]=y,printf("%lld\n", s[1].sum);
	}
	return 0;
}
