#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int h,w,n;
struct seg_tree{
	int l,r,mx;
}s[800005];
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r,s[id].mx=w;
	if(l==r)return;int mid=(l+r)>>1;
	build(id<<1,l,mid);build(id<<1|1,mid+1,r);
}
int find(int id,int po){
	if(s[id].l==s[id].r){
		s[id].mx-=po;return s[id].l;
	}
	int lid=id<<1,rid=lid|1,tmp;
	if(s[lid].mx>=po)tmp=find(lid,po);
	else tmp=find(rid,po);
	s[id].mx=max(s[lid].mx,s[rid].mx);
	return tmp;
}
int main(){
//	freopen("test.in","r",stdin);
	while(scanf("%d%d%d", &h, &w, &n)!=EOF){
		h=min(h,n);build(1,1,h);
		for(int ww;n--;){
			ww=read();
			if(s[1].mx>=ww)printf("%d\n", find(1,ww));
			else puts("-1");
		}
	}
	return 0;
}
