#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,v[400005],ls[400005],rs[400005],siz;
void build(int x){
	v[x]=read();
	if(v[x])return;
	build(ls[x]=++siz);
	build(rs[x]=++siz);
}
int root[400005],sz;
struct seg_tree{
	int sum,ls,rs;
}s[4000005];
void pushup(int id){
	s[id].sum=s[s[id].ls].sum+s[s[id].rs].sum;
}
void modify(int &id,int l,int r,int val){
	if(!id)id=++sz;
	if(l==r){s[id].sum=1;return;}
	int mid=(l+r)>>1;
	if(mid>=val)modify(s[id].ls,l,mid,val);
	else modify(s[id].rs,mid+1,r,val);
	pushup(id);
}
ll ans,ans1,ans2;
int merge(int x,int y){
	if((!x)||(!y))return x|y;
	ans1+=(ll)s[s[x].rs].sum*s[s[y].ls].sum;
	ans2+=(ll)s[s[x].ls].sum*s[s[y].rs].sum;
	s[x].ls=merge(s[x].ls,s[y].ls);
	s[x].rs=merge(s[x].rs,s[y].rs);
	pushup(x);
	return x;
}
void query(int id){
	if(!id)return;
	query(ls[id]),query(rs[id]);
	if(v[id])return;
	ans1=ans2=0;
	root[id]=merge(root[ls[id]],root[rs[id]]);
	ans+=min(ans1,ans2);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read();build(siz=1);
	for(int i=1;i<=siz;i++)if(v[i])
		modify(root[i],1,n,v[i]);
	query(1);
	printf("%lld\n", ans);
	return 0;
}
