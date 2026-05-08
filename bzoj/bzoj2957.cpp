#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct seg_tree{
	double mx;int sz;
}s[400005];
#define lid id<<1
#define rid lid|1
int get(int id,int l,int r,double val){
	if(l==r)return s[id].mx>val;int mid=(l+r)>>1;
	if(s[lid].mx<val)return get(rid,mid+1,r,val);
	return s[id].sz-s[lid].sz+get(lid,l,mid,val);
}
void update(int id,int l,int r){
	s[id].mx=max(s[lid].mx,s[rid].mx);
	s[id].sz=s[lid].sz+get(rid,l,r,s[lid].mx);
}
void modify(int id,int l,int r,int po,double val){
	if(l==r){s[id].mx=val,s[id].sz=1;return;}
	int mid=(l+r)>>1;if(mid>=po)modify(lid,l,mid,po,val);
	else modify(rid,mid+1,r,po,val);update(id,mid+1,r);
}
int main(){
	for(int n=read(),m=read(),x,y;m--;){
		x=read(),y=read();
		modify(1,1,n,x,(double)y/x);
		printf("%d\n", s[1].sz);
	}
	return 0;
}
