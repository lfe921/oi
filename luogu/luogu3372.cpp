#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstring>
#define maxn 200009
#define lid (id<<1)
#define rid (id<<1|1)
using namespace std;
int m[maxn];
struct tree{
	long long l,r,lazy,sum;
}c[maxn*4];
void putdown(int id){
	if(c[id].lazy&&c[id].l!=c[id].r){
		c[rid].lazy+=c[id].lazy;
		c[lid].lazy+=c[id].lazy;
		c[lid].sum+=c[id].lazy*(c[lid].r-c[lid].l+1);
		c[rid].sum+=c[id].lazy*(c[rid].r-c[rid].l+1);
		c[id].lazy=0;
	}
}
void build(int id,int l,int r){
	c[id].l=l;
	c[id].r=r;
	if(l==r){
//		c[id].lazy=m[l];
		c[id].sum=m[r];
		return;
	}
	int mid=(l+r)/2;
	build(lid,l,mid);
	build(rid,mid+1,r);
	c[id].sum=c[lid].sum+c[rid].sum;
}
void modify(int id,int l,int r,int val){
	putdown(id);
	if(c[id].l==l&&c[id].r==r){
		c[id].lazy+=val;
		c[id].sum+=val*(c[id].r-c[id].l+1);
		return;
	}
	int mid=(c[id].l+c[id].r)/2;
	if(r<=mid){
		modify(lid,l,r,val);
	}
	else if(l>mid){
		modify(rid,l,r,val);
	}
	else{
		modify(lid,l,mid,val);
		modify(rid,mid+1,r,val);
	}
	c[id].sum=c[lid].sum+c[rid].sum;
}
long long ask(int id,int l,int r){
	putdown(id);
	if(c[id].l==l&&c[id].r==r){
		return c[id].sum;
	}
	int mid=(c[id].l+c[id].r)/2;
	if(r<=mid){
		return ask(lid,l,r);
	}
	if(l>mid){
		return ask(rid,l,r);
	}
	return (ask(lid,l,mid)+ask(rid,mid+1,r));
}
int main(){
	int n,w,x,h,y,i,luogu;
	cin>>n>>luogu;
	for(i=1;i<=n;i++){
		cin>>m[i];
	}
	build(1,1,n);
	for(i=1;i<=luogu;i++){
		cin>>w;
		if(w==1){
			cin>>x>>h>>y;
			modify(1,x,h,y);
		}
		else{
			cin>>x>>h;
			long long yjq=ask(1,x,h);
			cout<<yjq<<endl;
		}
	}
	return 0;
}
