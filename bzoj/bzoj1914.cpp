/*
极角排序后对于某个点x，其与原点连线所在直线将平面划分为两部分.
若一个部分有t个点，在这t个中任取2个与x显然不构成黄金三角形，答案就是所有三角形去掉非黄金三角形，发现对于每个点只统计某个方向的半平面内的点就能不重不漏.
具体实现过程可以用俩指针或者二分.
*/
#include<bits/stdc++.h>
#define pi acos(-1.0)
#define inf 1000000000
#define ll long long
using namespace std;
int read() {
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9') {if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int n;
ll ans;
struct data {
	ll x,y;
	double angle;
} a[100005];
ll operator*(data a,data b) {
	return a.x*b.y-a.y*b.x;
}
bool operator<(data a,data b) {
	return a.angle<b.angle;
}
void solve() {
	int r=1,t=0;
	for(int i=1; i<=n; i++) {
		while((r%n+1)!=i&&a[i]*a[r%n+1]>=0)t++,r++;
		ans+=(ll)t*(t-1)/2;
		t--;
	}
}
int main() {
	n=read();
	for(int i=1; i<=n; i++) {
		a[i].x=read(),a[i].y=read();
		a[i].angle=atan2(a[i].y,a[i].x);
	}
	sort(a+1,a+n+1);
	solve();
	printf("%lld\n",(ll)n*(n-1)*(n-2)/6-ans);
	return 0;
}
