#include<bits/stdc++.h>
#define ll long long
#define mod 20100403
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int fac[2000005],inv[2000005],n,m;
int C(int n,int m){
	return (ll)fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=(ll)ret*x%mod;
	return ret;
}
int main(){
	n=read(),m=read(),fac[0]=1;
	for(int i=1;i<=n+m;i++)fac[i]=(ll)fac[i-1]*i%mod;
	inv[n+m]=Q_P(fac[n+m],mod-2);
	for(int i=n+m;i>=1;i--)inv[i-1]=(ll)inv[i]*i%mod;
	printf("%d\n", (C(n+m,n)-C(n+m,n+1)+mod)%mod);
	return 0;
}
