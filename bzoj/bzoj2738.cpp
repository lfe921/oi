#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,Q,M,mx,a[250005],t1[250005],t2[250005],po,ans[250005];
struct BIT{
	int c[505][505];
	void add(int x,int y,int v){
		for(int i=x;i<=n;i+=(i&-i))
			for(int j=y;j<=n;j+=(j&-j))
				c[i][j]+=v;
	}
	int ask(int x,int y){
		int R=0;for(;x;x-=(x&-x))
			for(int i=y;i;i-=(i&-i))
				R+=c[x][i];return R;
	}
	int Ask(int l1,int r1,int l2,int r2){
		return ask(l2,r2)-ask(l1,r2)-ask(l2,r1)+ask(l1,r1);
	}
	int ask(int l1,int r1,int l2,int r2){
		return Ask(l1-1,r1-1,l2,r2);
	}
}c;
struct modify{
	int l,r,x;
	inline bool operator < (const modify &B) const {return x<B.x;}
}m[250005];
struct query{
	int l1,r1,l2,r2,x;
	void Read(){l1=read(),r1=read(),l2=read(),r2=read(),x=read();}
	int rnk(){return c.ask(l1,r1,l2,r2);}
}q[60005];
void B_S(int lid,int rid,int l,int r){
	if(lid>rid||l==r)return;
	int mid=(l+r)>>1,po1=0,po2=0;
	for(;m[po+1].x<=mid&&po<M;c.add(m[po].l,m[po].r,1))po++;
	for(;m[po].x>mid;po--)c.add(m[po].l,m[po].r,-1);
	for(int i=lid;i<=rid;i++){
		(q[a[i]].rnk()>=q[a[i]].x)?t1[++po1]=a[i],ans[a[i]]=mid:t2[++po2]=a[i];
	}
	for(int i=1;i<=po1;i++)a[lid+i-1]=t1[i];
	for(int i=1;i<=po2;i++)a[lid+po1+i-1]=t2[i];
	B_S(lid,lid+po1-1,l,mid),B_S(lid+po1,rid,mid+1,r);
}
int main(){
	n=read(),Q=read();
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
		m[++M].l=i,m[M].r=j,m[M].x=read(),mx=max(mx,m[M].x);
	sort(m+1,m+1+M);
	for(int i=1;i<=M;i++)a[i]=i;
	for(int i=1;i<=Q;i++)q[i].Read();
	B_S(1,Q,0,mx+1);
	for(int i=1;i<=Q;i++)printf("%d\n", ans[i]);
	return 0;
}
