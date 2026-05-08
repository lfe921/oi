#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,k,a[500005];
bool check1(long long M){
	long long S=0;for(int i=1;i<=n;i++)
		S+=M>a[i]?M-a[i]:0;return S<=k;
}
bool check2(long long M){
	long long S=0;for(int i=1;i<=n;i++)
		S+=a[i]>M?a[i]-M:0;return S<=k;
}
int main(){
	n=read(),k=read();long long sum=0;
	for(int i=1;i<=n;i++)
		a[i]=read(),sum+=a[i];
	long long l=1,r=sum/n,ans1=0,ans2=0,mid;
	for(mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
		check1(mid)?l=mid+1,ans1=mid:r=mid-1;
	l=sum%n?sum/n+1:sum/n,r=1000000000;
	for(mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
		check2(mid)?r=mid-1,ans2=mid:l=mid+1;
	printf("%lld\n", ans2-ans1);
	return 0;
}
