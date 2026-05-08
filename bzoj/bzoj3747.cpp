/*
nxt[i]记录第i天的电影下次播放时间. 
枚举区间左端点，线段树维护每个位置作为右端点的答案. 
考虑l-r的左端点变为l+1. 
发现l到nxt[l]-1的答案减少w[f[l]]. 
而nxt[l]到nxt[nxt[l]]-1增加w[f[l]]. 
线段树维护，支持区间修改以及查询最大值. 
*/
#include<bits/stdc++.h>
#define ll long long
#define _ 1000005
#define __ 4000005
#define lid id<<1
#define rid lid|1
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,f[_],w[_],nxt[_],lst[_];ll ans;
struct seg_tree{
	int l,r;
	ll mx,tag;
}s[__];
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r;
	if(l==r){s[id].mx=s[id].tag=0;return;}
	int mid=(l+r)>>1;
	build(lid,l,mid);
	build(rid,mid+1,r);
}
void pushdown(int id){
	if(!s[id].tag||s[id].l==s[id].r)return;
	s[lid].mx+=s[id].tag,s[lid].tag+=s[id].tag;
	s[rid].mx+=s[id].tag,s[rid].tag+=s[id].tag;
	s[id].tag=0;
}
void pushup(int id){s[id].mx=max(s[lid].mx,s[rid].mx);}
void modify(int id,int l,int r,int val){
	pushdown(id);
	if(s[id].l==l&&s[id].r==r){
		s[id].mx+=val,s[id].tag=val;return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)modify(lid,l,r,val);
	else if(mid<l)modify(rid,l,r,val);
	else modify(lid,l,mid,val),modify(rid,mid+1,r,val);
	pushup(id);
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)f[i]=read();
	for(int i=1;i<=m;i++)w[i]=read();
	for(int i=1;i<=m;i++)lst[i]=n+1;
	for(int i=n;i;i--)
		nxt[i]=lst[f[i]],lst[f[i]]=i;
	build(1,1,n);
	for(int i=1; i<=m; i++)if(lst[i]!=n+1)
		modify(1,lst[i],nxt[lst[i]]-1,w[i]);
	for(int i=1;i<=n;i++){
		ans=max(ans,s[1].mx);
		modify(1,i,nxt[i]-1,-w[f[i]]);
		if(nxt[i]!=n+1)modify(1,nxt[i],nxt[nxt[i]]-1,w[f[i]]);
	}
	printf("%lld\n", ans);
	return 0;
}
