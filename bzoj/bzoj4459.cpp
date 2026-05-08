#include<bits/stdc++.h>
using namespace std;
inline long long read() {
	long long x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int main() {
	long long n=read(),ans=1,tmp;
	for(long long i=2;i*i<=n;i++)if(n%i==0){
		for(tmp=0;n%i==0;n/=i)tmp++;
		ans=ans*(tmp<<1LL|1LL);
	}
	if(n>1)ans=ans+(ans<<1LL);
	printf("%lld\n", (ans+1LL)>>1LL);
	return 0;
}
