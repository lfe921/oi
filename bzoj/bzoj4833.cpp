//https://blog.csdn.net/Charlie_jilei/article/details/80152182
//https://www.cnblogs.com/zsnuo/p/8920277.html
//https://blog.csdn.net/qq_36808030/article/details/79825190
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar());
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+ch-'0';
	return x;
}
int n,mod,f[1000005],h[1000005],sum=1,ans;
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=1LL*x*x%mod)
		if(y&1)ret=1LL*ret*x%mod;
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	for(int T=read();T--;sum=1,ans=0){
		n=read(),mod=read(),f[1]=h[1]=1;
		for(int i=2;i<=n;i++)
			f[i]=h[i]=(1LL*f[i-1]*2+f[i-2])%mod;
		for(int i=1,inv;i<=n;i++){
			inv=Q_P(h[i],mod-2);
			for(int j=i+i;j<=n;j+=i)h[j]=1LL*h[j]*inv%mod;
		}
		for(int i=1;i<=n;i++)
			sum=1LL*sum*h[i]%mod,ans=(ans+1LL*sum*i)%mod;
		printf("%d\n", ans);
	}
	return 0;
}
