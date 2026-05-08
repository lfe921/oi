#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[100005],po;
struct Modify{
	int op,l,r;
}M[100005];
namespace Binary_Search{
	int mid;
	struct Segment_Tree{
		struct seg_tree{
			int sum,tag;
		}s[400005];
		#define lid id<<1
		#define rid lid|1
		void build(int id,int l,int r){
			s[id].tag=0;
			if(l==r){s[id].sum=(a[l]>mid);return;}
			int mid=(l+r)>>1;
			build(lid,l,mid);
			build(rid,mid+1,r);
			s[id].sum=s[lid].sum+s[rid].sum;
		}
		void pushdown(int id,int l,int r){
			s[lid].tag=s[id].tag,s[rid].tag=s[id].tag,s[id].tag=0;int mid=(l+r)>>1;
			s[lid].sum=(s[lid].tag^2?mid-l+1:0),s[rid].sum=(s[rid].tag^2?r-mid:0);
		}
		void modify(int id,int l,int r,int ml,int mr,int v){
			if(l==ml&&r==mr){s[id].tag=v,s[id].sum=(v^2?r-l+1:0);return;}
			if(s[id].tag)pushdown(id,l,r);int mid=(l+r)>>1;
			if(mid>=mr)modify(lid,l,mid,ml,mr,v);else
			if(mid<ml)modify(rid,mid+1,r,ml,mr,v);else
			modify(lid,l,mid,ml,mid,v),modify(rid,mid+1,r,mid+1,mr,v);
			s[id].sum=s[lid].sum+s[rid].sum;
		}
		void Modify(int id,int l,int r,int ml,int mr,int v){
			if(ml<=mr)modify(id,l,r,ml,mr,v);
		}
		int query(int id,int l,int r,int ql,int qr){
			if(l==ql&&r==qr)return s[id].sum;
			if(s[id].tag)pushdown(id,l,r);int mid=(l+r)>>1;
			if(mid>=qr)return query(lid,l,mid,ql,qr);else
			if(mid<ql)return query(rid,mid+1,r,ql,qr);else
			return query(lid,l,mid,ql,mid)+query(rid,mid+1,r,mid+1,qr);
		}
	}s;
	bool check(){
		s.build(1,1,n);
		for(int i=1,tmp;i<=m;i++){
			if(M[i].op){
				tmp=s.query(1,1,n,M[i].l,M[i].r);
				s.Modify(1,1,n,M[i].l,M[i].l+tmp-1,1);
				s.Modify(1,1,n,M[i].l+tmp,M[i].r,2);
			}
			else {
				tmp=s.query(1,1,n,M[i].l,M[i].r);
				s.Modify(1,1,n,M[i].r-tmp+1,M[i].r,1);
				s.Modify(1,1,n,M[i].l,M[i].r-tmp,2);
			}
		}
		return !s.query(1,1,n,po,po);
	}
	int B_S(){
		n=read(),m=read();int l=0x3f3f3f3f,r=0,ret;
		for(int i=1;i<=n;i++)
			a[i]=read(),l=min(l,a[i]),r=max(r,a[i]);
		for(int i=1;i<=m;i++)
			M[i].op=read(),M[i].l=read(),M[i].r=read();
		for(po=read(),mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
			check()?ret=mid,r=mid-1:l=mid+1;return ret;
	}
}
int main(){
	printf("%d\n", Binary_Search::B_S());
	return 0;
}
