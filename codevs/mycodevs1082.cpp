#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#define lid (id<<1)
#define rid (id<<1|1)
using namespace std;//system("fc 19890604.cpp 1082.cpp"); 
long long n,m[200009],b;
struct tree {
	long long l,r;
	long long lazy,sum;
} c[800010];
void putdown(int id) {
	if(c[id].lazy&&c[id].l!=c[id].r) {
		c[lid].lazy+=c[id].lazy;
		c[rid].lazy+=c[id].lazy;
		c[lid].sum+=c[id].lazy*(c[lid].r-c[lid].l+1);
		c[rid].sum+=c[id].lazy*(c[rid].r-c[rid].l+1);
		c[id].lazy=0;
	}
}
void build(int id,int l,int r) {
	c[id].l=l;
	c[id].r=r;
	if(l==r) {
		c[id].sum=m[l];
		return;
	}
	int mid=(l+r)>>1;
	build(lid,l,mid);
	build(rid,mid+1,r);
	c[id].sum=c[lid].sum+c[rid].sum;
}
void modify(int id,int l,int r,int val) {
	putdown(id);
	if(c[id].l==l&&c[id].r==r) {
		c[id].lazy+=val;
		c[id].sum+=val*(c[id].r-c[id].l+1);
		return;
	}
	int mid=(c[id].l+c[id].r)>>1;
	if(r<=mid)modify(lid,l,r,val);
	if(l>mid)modify(rid,l,r,val);
	else {
		modify(lid,l,mid,val);
		modify(rid,mid+1,r,val);
	}
	c[id].sum=c[lid].sum+c[rid].sum;
}
long long ask(int id,int l,int r) {
	putdown(id);
	if(c[id].l==l&&c[id].r==r)
		return c[id].sum;
	int mid=(c[id].l+c[id].r)>>1;
	if(r<=mid)return ask(lid,l,r);
	if(l>mid)return ask(rid,l,r);
	return (ask(lid,l,mid)+ask(rid,mid+1,r));
}
int main() {
	int wxh,yjq,lxs;
	scanf("%d", &n);
	for(int i=1; i<=n; i++)
		scanf("%d", &m[i]);
	build(1,1,n);
	scanf("%d", &n);
	for(int i=1; i<=n; i++) {
		scanf("%d", &b);
		if(b==1) {
			cin>>wxh>>yjq>>lxs;
			modify(1,wxh,yjq,lxs);
		}
		else {
			cin>>wxh>>yjq;
			long long tmgcd=ask(1,wxh,yjq);
			cout<<tmgcd<<endl;
		}
	}
	return 0;
}
