#include<bits/stdc++.h>
#define ll unsigned int
#define rd(a) a=read()
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[50005],t1[50005],t2[50005];
ll ans[50005];
struct query{
	int op,l,r,x;
	void Read(){op=read(),l=read(),r=read(),x=read();}
}q[50005];
int APP;
struct BIT{
	struct Bit{
		int app[50005];ll c[50005],R;
		void add(int x,int v){
			for(;x<=n;c[x]+=v,x+=(x&-x))if(app[x]!=APP)app[x]=APP,c[x]=0;
		}
		ll ask(int x){
			for(R=0;x;R+=c[x],x-=(x&-x))if(app[x]!=APP)app[x]=APP,c[x]=0;return R;
		}
	} c1,c2;
	void add(int l,int r){
		c1.add(l,1),c1.add(r+1,-1),c2.add(l,l),c2.add(r+1,-(r+1));
	}
	ll ask(int l,int r){
		return c1.ask(r)*(r+1)-c2.ask(r)-(c1.ask(l-1)*l-c2.ask(l-1));
	}
}c;
void cdq(int lid,int rid,int l,int r){
	if(l==r){
		for(int i=lid;i<=rid;i++)
			if(q[a[i]].op==2)ans[a[i]]=l;
		return;
	}
	int mid=(l+r)>>1,tp1=0,tp2=0;
	APP++;ll tmp;
	for(int i=lid;i<=rid;i++){
		if(q[a[i]].op==1){
			if(q[a[i]].x<=mid)t1[++tp1]=a[i];
			else t2[++tp2]=a[i],c.add(q[a[i]].l,q[a[i]].r);
		}
		else {
			tmp=c.ask(q[a[i]].l,q[a[i]].r);
			if(tmp>=q[a[i]].x)t2[++tp2]=a[i];
			else q[a[i]].x-=tmp,t1[++tp1]=a[i];
		}
	}
	for(int i=1;i<=tp1;i++)a[lid+i-1]=t1[i];
	for(int i=1;i<=tp2;i++)a[lid+i+tp1-1]=t2[i];
	cdq(lid,lid+tp1-1,l,mid);
	cdq(lid+tp1,rid,mid+1,r);
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++)q[i].Read(),a[i]=i;
	cdq(1,m,1,n);
	for(int i=1;i<=m;i++)
		if(q[i].op==2)printf("%d\n", ans[i]);
	return 0;
}
