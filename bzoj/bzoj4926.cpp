//https://blog.csdn.net/werkeytom_ftd/article/details/73065477
//https://mcfx.us/archives/238/
//https://blog.csdn.net/sdfzyhx/article/details/72957958
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar());
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+ch-'0';
	return x;
}
ll n,ans,a[5000005];
int top,m;
int main(){
	n=read(),m=read(),top=m;
	for(int i=0;i<=m;i++)a[i]=1;
	for(int i=m+1;;top=i,i++){
		a[i]=a[i-1]+a[i-m];
		if(a[i]>n)break;
	}
	for(int i=top;i>=1;i--)
		if(n>=a[i])n-=a[i],ans+=a[i-1];
	printf("%lld\n", ans);
}
