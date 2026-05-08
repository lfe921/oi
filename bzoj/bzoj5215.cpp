#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,a[5000005];
ll f[2][90005],ans;
inline void add(ll &x,ll y){x+=y;if(x>=mod)x-=mod;}
int fac[10000006],inv[10000005];
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=(ll)ret*x%mod;
	return ret;
}
void init(){
	fac[0]=1;
	for(int i=1;i<=10000000;i++)fac[i]=(ll)fac[i-1]*i%mod;
	inv[10000000]=Q_P(fac[10000000],mod-2);
	for(int i=10000000;i>=1;i--)inv[i-1]=(ll)inv[i]*i%mod;
}
ll C(int n,int m){
	return (ll)fac[n]*inv[m]%mod*inv[n-m]%mod; 
}
int main(){
	n=read(),m=read(),k=read(),init();
	for(int i=1;i<=m;i++)a[i]=read();
	n-=m;int sum=0,now=0;ll tmp;f[0][0]=1;
	for(int i=1;i<=m;i++,now^=1){
		sum+=a[i],tmp=0;
		for(int j=0;j<=sum;j++){
			add(tmp,f[now][j]);
			if(j>a[i])add(tmp,mod-f[now][j-a[i]-1]);
			f[now^1][j]=tmp;
		}
	}
	if(n){
		for(int i=min(sum,k);i>=0;i--)
			add(ans,f[now][i]*C(k-i+n-1,k-i)%mod);
		printf("%lld\n", ans);
	}
	else {
		if(sum>=k)printf("%lld\n", f[now][k]);
		else puts("0");
	}
	return 0;
}
