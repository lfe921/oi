#include<bits/stdc++.h>
#define getmid int mid=(s[id].l+s[id].r)>>1
#define getson int lid=id<<1,rid=lid|1
#define swp(a,b) a^=b^=a^=b
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m;
struct seg_tree{
	int l,r,sum[2],mxl[2],mxr[2],mx[2],tag;
}s[400005];
void pushback(int id){
	getson;s[id].tag=-1;
	for(int i=0;i<=1;i++){
	s[id].sum[i]=s[lid].sum[i]+s[rid].sum[i];
	s[id].mxl[i]=s[lid].mxl[i],s[id].mxr[i]=s[rid].mxr[i];
	if(s[lid].mxl[i]==s[lid].r-s[lid].l+1)
		s[id].mxl[i]+=s[rid].mxl[i];
	if(s[rid].mxr[i]==s[rid].r-s[rid].l+1)
		s[id].mxr[i]+=s[lid].mxr[i];
	s[id].mx[i]=s[lid].mxr[i]+s[rid].mxl[i];
	s[id].mx[i]=max(s[id].mx[i],max(s[lid].mx[i],s[rid].mx[i]));
	}
}
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r,s[id].tag=-1;
	if(l==r){int x=read();
		s[id].sum[0]=s[id].mx[0]=s[id].mxl[0]=s[id].mxr[0]=(!(x^0));
		s[id].sum[1]=s[id].mx[1]=s[id].mxl[1]=s[id].mxr[1]=(!(x^1));
		return;
	}
	getmid;build(id<<1,l,mid);build(id<<1|1,mid+1,r);
	pushback(id);
}
void downrev(int id){
	if(s[id].tag==2)s[id].tag=-1;else
	if(s[id].tag==-1)s[id].tag=2;else
	s[id].tag^=1;
	swp(s[id].sum[0],s[id].sum[1]);
	swp(s[id].mx[0],s[id].mx[1]);
	swp(s[id].mxl[0],s[id].mxl[1]);
	swp(s[id].mxr[0],s[id].mxr[1]);
}
void downcol(int id,int val){
	s[id].tag=val;
	s[id].sum[0]=s[id].mx[0]=s[id].mxl[0]=s[id].mxr[0]=(val==0)?(s[id].r-s[id].l+1):0;
	s[id].sum[1]=s[id].mx[1]=s[id].mxl[1]=s[id].mxr[1]=(val==1)?(s[id].r-s[id].l+1):0;
}
void pushdown(int id){
	if(s[id].tag==-1)return;
	else if(s[id].tag==2)downrev(id<<1),downrev(id<<1|1);//·­×ª. 
	else downcol(id<<1,s[id].tag),downcol(id<<1|1,s[id].tag);//ÑÕÉ«¸²¸Ç. 
	s[id].tag=-1;
}
void rev(int id,int l,int r){
	if(s[id].l==l&&s[id].r==r){downrev(id);return;}
	pushdown(id);getmid;getson;
	if(mid>=r)rev(lid,l,r);else
	if(mid<l)rev(rid,l,r);else
	rev(lid,l,mid),rev(rid,mid+1,r);
	pushback(id);
}
void modify(int id,int l,int r,int val){
	if(s[id].l==l&&s[id].r==r){downcol(id,val);return;}
	pushdown(id);getmid;getson;
	if(mid>=r)modify(lid,l,r,val);else
	if(mid<l)modify(rid,l,r,val);else
	modify(lid,l,mid,val),modify(rid,mid+1,r,val);
	pushback(id);
}
int query_sum(int id,int l,int r){
	if(s[id].l==l&&s[id].r==r)return s[id].sum[1];
	pushdown(id);getmid;getson;
	if(mid>=r)return query_sum(lid,l,r);else
	if(mid<l)return query_sum(rid,l,r);else
	return query_sum(lid,l,mid)+query_sum(rid,mid+1,r);
}
int query_max(int id,int l,int r){
	if(s[id].l==l&&s[id].r==r)return s[id].mx[1];
	pushdown(id);getmid;getson;
	if(mid>=r)return query_max(lid,l,r);
	else if(mid<l)return query_max(rid,l,r);
	int tmp=min(s[lid].mxr[1],mid-l+1)+min(s[rid].mxl[1],r-mid);
	return max(tmp,max(query_max(lid,l,mid),query_max(rid,mid+1,r)));
}
int main(){
	n=read(),m=read();int op,aa,bb;
	for(build(1,1,n);m--;){
		op=read(),aa=read()+1,bb=read()+1;
		if(op==3)printf("%d\n", query_sum(1,aa,bb));else
		if(op==4)printf("%d\n", query_max(1,aa,bb));else
		if(op==0||op==1)modify(1,aa,bb,op);else
		if(op==2)rev(1,aa,bb);
	}
	return 0;
}
