#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define N 200005
#define mid (l+r>>1)
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,m,num,root[N],ls[N*20],rs[N*20],tot,d[N],siz[N*20],e[N];
struct data {
	int val,id;
} c[N];
bool cmp(data a,data b) {return a.val<b.val;}
void build(int &a,int l,int r) {
	a=++tot;
	if(l==r) return;
	build(ls[a],l,mid);
	build(rs[a],mid+1,r);
}
void add(int &rt1,int rt2,int v,int l,int r) {
	rt1=++tot;  siz[rt1]=siz[rt2];
	ls[rt1]=ls[rt2]; rs[rt1]=rs[rt2];
	if(l==r) {siz[rt1]++;return;}
	if(v<=mid) add(ls[rt1],ls[rt2],v,l,mid);
	if(v>=mid+1) add(rs[rt1],rs[rt2],v,mid+1,r);
	siz[rt1]=siz[ls[rt1]]+siz[rs[rt1]];
}
int query(int rt1,int rt2,int l,int r,int k) {
	if(l==r) return e[l];
	int tmp=siz[ls[rt2]]-siz[ls[rt1]];
	if(tmp>=k) return query(ls[rt1],ls[rt2],l,mid,k);
	else return query(rs[rt1],rs[rt2],mid+1,r,k-tmp);
}
int main() {
	n=read(),m=read();
	rep(i,1,n) c[i].val=read(),c[i].id=i;
	sort(c+1,c+n+1,cmp);
	rep(i,1,n) {
		if(c[i].val!=c[i-1].val)num++;
		d[c[i].id]=num;
		e[num]=c[i].val;
	}
	build(root[0],1,num);
	rep(i,1,n) add(root[i],root[i-1],d[i],1,num);
	rep(i,1,m) {
		int x=read(),y=read(),k=read();
		printf("%d\n", query(root[x-1],root[y],1,num,k));
	}
	return 0;
}
/*
5 5
25957 6405 15770 26287 26465
2 2 1
3 4 1
4 5 1
1 2 2
4 4 1
*/
