#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define maxn 100005
using namespace std;
fastread
int n,m;
namespace BIT {
	int c[maxn],ret;
	void add(int i,int x) {
		for(; i<=n; i+=i&(-i))c[i]+=x;
	}
	int sum(int i) {
		ret=0;
		for(; i>0; i-=i&(-i))ret+=c[i];
		return ret;
	}
};
struct dot {
	int t, x, y;
} a[maxn], np[maxn];
int rxiao[maxn], lda[maxn];
ll ans[maxn];
void cdq(int l, int r) {
	using namespace BIT;
	if(l>=r)return;
	int mid=(l+r)>>1,l1=l,l2=mid+1;
	rep(i,l,r) {
		if(a[i].t<=mid)np[l1++]=a[i];
		else np[l2++]=a[i];
	}
	rep(i,l,r)a[i]=np[i];
	l1=l;
	rep(i,mid+1,r) { // 先找坐标更小，值更大的
		for (; l1<=mid&&np[l1].x<np[i].x; ++l1)add(np[l1].y,1);
		lda[np[i].t]+=(l1-l)-sum(np[i].y); //注意是+=
	}
	rep(i,l,l1-1)add(np[i].y,-1); //将树状数组清零
	l1=mid;
	dep(i,r,mid+1) { // 再找坐标更大，值更小的
		for (; l1>=l&&np[l1].x>np[i].x; --l1)add(np[l1].y,1);
		rxiao[ np[i].t ]+=sum(np[i].y - 1);
	}
	rep(i,l1+1,mid)add(np[i].y,-1);
	cdq(l, mid),cdq(mid+1, r);
}
int pos[maxn];
int main() {
	rd(n),rd(m);
	rep(i,1,n)rd(a[i].y),a[i].x=i,pos[a[i].y]=i;
	int t,tmr=n;
	rep(i,1,m)rd(t),a[pos[t]].t=tmr--;
	rep(i,1,n)if(!a[i].t)a[i].t=tmr--;
	cdq(1, n);
	rep(i,1,n)ans[i]=ans[i-1]+rxiao[i]+lda[i];
	dep(i,n,n-m+1)printf("%lld\n", ans[i]);
	return 0;
}
/*
5 4
1
5
3
4
2
5
1
4
2
*/
/*#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<algorithm>
#include<cstring>
#define inf 0x7fffffff
#define ll long long
#define N 100005
#define M 5000005
using namespace std;
inline ll read() {
	ll x=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0') {
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') {
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
ll ans;
int n,m,sz;
int A[30],B[30];
int num[N],pos[N],a1[N],a2[N];
int t[N],root[N];
int ls[M],rs[M],sum[M];
inline int lowbit(int x) {
	return x&(-x);
}
inline int getans(int x) {
	int tmp=0;
	for(int i=x; i; i-=lowbit(i))
		tmp+=t[i];
	return tmp;
}
void update(int &y,int l,int r,int x) {
	if(!y)y=++sz;
	sum[y]++;
	if(l==r)return;
	int mid=(l+r)>>1;
	if(x<=mid)update(ls[y],l,mid,x);
	else update(rs[y],mid+1,r,x);
}
int askmore(int x,int y,int num) {
	A[0]=B[0]=0;
	int tmp=0;
	x--;
	for(int i=x; i; i-=lowbit(i))A[++A[0]]=root[i];
	for(int i=y; i; i-=lowbit(i))B[++B[0]]=root[i];
	int l=1,r=n;
	while(l!=r) {
		int mid=(l+r)>>1;
		if(num<=mid) {
			for(int i=1; i<=A[0]; i++)tmp-=sum[rs[A[i]]];
			for(int i=1; i<=B[0]; i++)tmp+=sum[rs[B[i]]];
			for(int i=1; i<=A[0]; i++)A[i]=ls[A[i]];
			for(int i=1; i<=B[0]; i++)B[i]=ls[B[i]];
			r=mid;
		} else {
			for(int i=1; i<=A[0]; i++)A[i]=rs[A[i]];
			for(int i=1; i<=B[0]; i++)B[i]=rs[B[i]];
			l=mid+1;
		}
	}
	return tmp;
}
int askless(int x,int y,int num) {
	A[0]=B[0]=0;
	int tmp=0;
	x--;
	for(int i=x; i; i-=lowbit(i))A[++A[0]]=root[i];
	for(int i=y; i; i-=lowbit(i))B[++B[0]]=root[i];
	int l=1,r=n;
	while(l!=r) {
		int mid=(l+r)>>1;
		if(num>mid) {
			for(int i=1; i<=A[0]; i++)tmp-=sum[ls[A[i]]];
			for(int i=1; i<=B[0]; i++)tmp+=sum[ls[B[i]]];
			for(int i=1; i<=A[0]; i++)A[i]=rs[A[i]];
			for(int i=1; i<=B[0]; i++)B[i]=rs[B[i]];
			l=mid+1;
		} else {
			for(int i=1; i<=A[0]; i++)A[i]=ls[A[i]];
			for(int i=1; i<=B[0]; i++)B[i]=ls[B[i]];
			r=mid;
		}
	}
	return tmp;
}
int main() {
	n=read();
	m=read();
	for(int i=1; i<=n; i++) {
		num[i]=read();
		pos[num[i]]=i;
		a1[i]=getans(n)-getans(num[i]);
		ans+=a1[i];
		for(int j=num[i]; j<=n; j+=lowbit(j))
			t[j]++;
	}
	memset(t,0,sizeof(t));
	for(int i=n; i>=1; i--) {
		a2[i]=getans(num[i]-1);
		for(int j=num[i]; j<=n; j+=lowbit(j))
			t[j]++;
	}
	for(int i=1; i<=m; i++) {
		printf("%lld\n",ans);
		int x=read();
		x=pos[x];
		ans-=(a1[x]+a2[x]-askmore(1,x-1,num[x])-askless(x+1,n,num[x]));
		for(int j=x; j<=n; j+=lowbit(j))update(root[j],1,n,num[x]);
	}
	return 0;
}*/
