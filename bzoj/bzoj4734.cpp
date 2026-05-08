//https://trinkle23897.github.io/pdf/THUtraining2016-sum.pdf
#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,x,f[20005],fac,inv[20005],now;ll ans;
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=(ll)ret*x%mod;
	return ret;
}
int main(){
	n=read(),m=read(),x=read(),fac=now=1;
	for(int i=0;i<=m;i++){
		f[i]=read();if(i>1)fac=(ll)fac*i%mod;
	}
	inv[m]=Q_P(fac,mod-2);
	for(int i=m;i>=1;i--)inv[i-1]=(ll)inv[i]*i%mod;
	for(int k=0;k<=m;k++){
		ans=(ans+(ll)f[0]*now%mod*inv[k])%mod;
		for(int i=0,up=m-k;i<up;i++)
			f[i]=(f[i+1]-f[i]+mod)%mod;
		now=(ll)now*x%mod*(n-k)%mod;
	}
	printf("%lld\n", ans);
	return 0;
}
