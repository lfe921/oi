#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstdlib>
#include<cmath>
#include<string>
#include<cstring>
#include<ctime>
#include<vector>
#include<bitset>
#include<set>
#include<map>
#include<queue>
#define maxn 200009
#define lid (id<<1)
#define rid (id<<1|1)
using namespace std;
int m[maxn];
struct tree{
	long long l,r,lazy,sum;
}va[maxn*4];
void putdown(int id){
	if(va[id].lazy&&va[id].l!=va[id].r){
		va[rid].lazy+=va[id].lazy;
		va[lid].lazy+=va[id].lazy;
		va[lid].sum+=va[id].lazy*(va[lid].r-va[lid].l+1);
		va[rid].sum+=va[id].lazy*(va[rid].r-va[rid].l+1);
		va[id].lazy=0;
	}
}
void build(int id,int l,int r){
	va[id].l=l;
	va[id].r=r;
	if(l==r){
//		va[id].lazy=m[l];
		va[id].sum=m[r];
		return;
	}
	int mid=(l+r)/2;
	build(lid,l,mid);
	build(rid,mid+1,r);
	va[id].sum=va[lid].sum+va[rid].sum;
}
void modify(int id,int l,int r,int val){
	putdown(id);
	if(va[id].l==l&&va[id].r==r){
		va[id].lazy+=val;
		va[id].sum+=val*(va[id].r-va[id].l+1);
		return;
	}
	int mid=(va[id].l+va[id].r)/2;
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
	va[id].sum=va[lid].sum+va[rid].sum;
}
long long ask(int id,int l,int r){
	putdown(id);
	if(va[id].l==l&&va[id].r==r){
		return va[id].sum;
	}
	int mid=(va[id].l+va[id].r)/2;
	if(r<=mid){
		return ask(lid,l,r);
	}
	if(l>mid){
		return ask(rid,l,r);
	}
	return (ask(lid,l,mid)+ask(rid,mid+1,r));
}
int main(){
	freopen("1080.in","r",stdin);
	int n,w,x,h,y,i;
	cin>>n;
	for(i=1;i<=n;i++){
		cin>>m[i];
	}
	build(1,1,n);
	cin>>n;
	for(i=1;i<=n;i++){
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
