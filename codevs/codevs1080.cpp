#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#define lid (id<<1)
#define rid (id<<1|1)
using namespace std;
int n,m,a[100001],b,wxh,yjq;
struct tree {
	int l,r;
	int maxn,sum;
} c[400001];
void build(int id,int l,int r) {
	c[id].l=l;
	c[id].r=r;
	if(l==r) {
		c[id].sum=a[l];
		c[id].maxn=a[l];
		return;
	}
	int mid=(l+r)>>1;
	build(lid,l,mid);
	build(rid,mid+1,r);
	c[id].sum=c[lid].sum+c[rid].sum;
	c[id].maxn=max(c[lid].maxn,c[rid].maxn);
}
void modify(int id,int x,int val) {
	if(c[id].l==c[id].r) {
		c[id].sum+=val;
		return;
	}
	int mid=(c[id].l+c[id].r)>>1;
	modify(x>mid?rid:lid,x,val);
	c[id].sum=c[lid].sum+c[rid].sum;
}
int ask(int id,int l,int r) {
	int mid=(c[id].l+c[id].r)>>1;
	if(c[id].l==l&&c[id].r==r)
		return c[id].sum;
	if(r<=mid)return ask(lid,l,r);
	if(l>mid)return ask(rid,l,r);
	return ask(lid,l,mid)+ask(rid,mid+1,r);
}
int main() {
	scanf("%d", &n);
	for(int i=1; i<=n; i++)
		scanf("%d", &a[i]);
	build(1,1,n);	
	scanf("%d", &m);
	for(int i=1; i<=m; i++) {
		scanf("%d", &b);
		if(b==1) {
			cin>>wxh>>yjq;
			modify(1,wxh,yjq);
		} 
		else {
			cin>>wxh>>yjq;
			cout<<ask(1,wxh,yjq)<<endl;
		}
	}
	return 0;
}
