#include<bits/stdc++.h>
using namespace std;
inline long long read() {
	long long x=0,f=1;  char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
long long n,q,mod,maxn,minn,a[80005],l,r,x;
char ch;
void init() {
	for(long long i=1,tot=0; i<=n; i++) {
		tot+=a[i];
		long long tmp=(tot*i)%mod;
		if(tmp>=minn&&tmp<=maxn) a[i]=1;
		else a[i]=0;
		a[i]+=a[i-1];
	}
}
void A() {x=read(),a[l]+=x,a[r+1]-=x;}//为了前缀和优化  
void Q() {
	long long sum=0;
	for(long long i=1,tot=0; i<=r; i++) {
		tot+=a[i];//前缀和优化  
		long long tmp=(tot*i)%mod;
		if(i>=l&&tmp>=minn&&tmp<=maxn)
			sum++;
	}
	printf("%lld\n", sum);
}
main() {
	n=read(),q=read(),mod=read(),minn=read(),maxn=read();
	while(q--) {
		scanf("\n%c%lld%lld", &ch, &l, &r);
		if(ch=='A') A();
		else Q();
	}
	init();
	long long query=read();
	while(query--) {
		l=read(),r=read();
		printf("%lld\n",a[r]-a[l-1]);
	}
}
