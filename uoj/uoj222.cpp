#include<bits/stdc++.h>
using namespace std;
template<typename T> inline void read(T &x){
	x=0;bool f=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())f|=ch=='-';
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1LL)+(x<<3LL)+ch-'0';
	x=f?-x:x;
}
template<typename T> inline void updmin(T &x,T y){x=x<y?x:y;}
int n,m,ans;
struct line{
	int l,r,len;
	inline bool operator < (const line &B) const {return len<B.len;}
}li[500005];
int lsh[1000005],lxs;
void init(){
	read(n),read(m),ans=0x3f3f3f3f;
	for(int i=1;i<=n;i++){
		read(li[i].l),lsh[++lxs]=li[i].l;
		read(li[i].r),lsh[++lxs]=li[i].r;
		li[i].len=li[i].r-li[i].l+1;
	}
	sort(lsh+1,lsh+1+lxs);
	lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
	for(int i=1;i<=n;i++){
		li[i].l=lower_bound(lsh+1,lsh+1+lxs,li[i].l)-lsh;
		li[i].r=lower_bound(lsh+1,lsh+1+lxs,li[i].r)-lsh;
	}
	sort(li+1,li+1+n);
}
int sum[4000005],tag[4000005];
#define lid id<<1
#define rid lid|1
void pushdown(int id){
	sum[lid]+=tag[id],tag[lid]+=tag[id];
	sum[rid]+=tag[id],tag[rid]+=tag[id];
}
void modify(int id,int l,int r,int ml,int mr,int v){
	if(l==ml&&r==mr){sum[id]+=v,tag[id]+=v;return;}
	if(tag[id])pushdown(id),tag[id]=0;int mid=(l+r)>>1;
	if(mid>=mr)modify(lid,l,mid,ml,mr,v);else
	if(mid<ml)modify(rid,mid+1,r,ml,mr,v);else
	modify(lid,l,mid,ml,mid,v),modify(rid,mid+1,r,mid+1,mr,v);
	sum[id]=max(sum[lid],sum[rid]);
}
int main(){
	init();
	for(int hd=1,tl=1;tl<=n;tl++){
		for(modify(1,1,lxs,li[tl].l,li[tl].r,1);sum[1]>=m;hd++){
			updmin(ans,li[tl].len-li[hd].len);
			modify(1,1,lxs,li[hd].l,li[hd].r,-1);
		}
	}
	printf("%d\n", ans==0x3f3f3f3f?-1:ans);
	return 0;
}
