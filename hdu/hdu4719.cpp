#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read() {
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,l;ll ans;
struct node{
	ll h,po;
}a[100005];
bool cmp(node A,node B){
	return A.h==B.h?A.po>B.po:A.h<B.h;
}
struct seg_tree{
	ll l,r;ll mx;
}s[400005];
void build(ll id,ll l,ll r){
	s[id].l=l,s[id].r=r,s[id].mx=-1;
	if(l==r)return;ll mid=(l+r)>>1;
	build(id<<1,l,mid);build(id<<1|1,mid+1,r);
}
void modify(ll id,ll po,ll v){
	if(s[id].l==s[id].r){
		s[id].mx=max(s[id].mx,v);
		return;
	}
	ll mid=(s[id].l+s[id].r)>>1;
	ll lid=id<<1,rid=lid|1;
	if(mid>=po)modify(lid,po,v);
	else modify(rid,po,v);
	s[id].mx=max(s[lid].mx,s[rid].mx);
}
ll query(ll id,ll l,ll r){
	if(s[id].l==l&&s[id].r==r)return s[id].mx;
	ll mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)return query(id<<1,l,r);
	else if(mid<l)return query(id<<1|1,l,r);
	else return max(query(id<<1,l,mid),query(id<<1|1,mid+1,r));
}
int main(){
//	freopen("test.in","r",stdin);
	for(ll T=read(),c=1;c<=T;c++){
		n=read(),l=read(),ans=0;
		for(ll i=1;i<=n;i++)
			a[i].h=read(),a[i].po=i;
		sort(a+1,a+1+n,cmp);bool j=0;
		build(1,0,n);modify(1,0,0);
		for(ll i=1;i<=n;i++){
			ll tmp=query(1,max(a[i].po-l,0LL),a[i].po-1);
		//	cout<<a[i].po<<" "<<tmp<<endl;
			if(tmp==-1){
				if(a[i].po==n){j=1;break;}
				continue;
			}
			if(a[i].po==n){ans=tmp+a[i].h*a[i].h;break;}
			modify(1,a[i].po,tmp+a[i].h*a[i].h-a[i].h);
		}
		if(j)printf("Case #%lld: No solution\n", c);
		else printf("Case #%lld: %lld\n", c, ans);
	}
	return 0;
}
