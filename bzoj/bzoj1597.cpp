#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,tot,q[50005],l,r;
ll x[50005],y[50005],f[50005];
struct data {
	ll x,y;
} a[50005];
inline bool cmp(data a,data b) {return a.x==b.x?a.y<b.y:a.x<b.x;}
inline double calc(int a,int b) {return (double)(f[b]-f[a])/(y[a+1]-y[b+1]);}
int main() {
	n=read();
	for(int i=1; i<=n; i++)a[i].x=read(),a[i].y=read();
	sort(a+1,a+n+1,cmp);
	for(int i=1; i<=n; i++) {
		while(tot&&a[i].y>=y[tot])tot--;
		x[++tot]=a[i].x,y[tot]=a[i].y;
	}
	for(int i=1; i<=tot; i++) {
		while(l<r&&calc(q[l],q[l+1])<x[i])l++;
		f[i]=f[q[l]]+y[q[l]+1]*x[i];
		while(l<r&&calc(q[r],i)<calc(q[r-1],q[r]))r--;
		q[++r]=i;
	}
	printf("%lld\n", f[tot]);
	return 0;
}
