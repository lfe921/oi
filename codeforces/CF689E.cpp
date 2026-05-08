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
int n,k,l[200005],r[200005];
int lsh[400005],lxs,cnt[800005];
ll ans,fac[200005],inv[200005];
ll Q_P(ll x,int y){
	ll ret=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
void init(){
	fac[0]=1;
	for(int i=1;i<=200000;i++)fac[i]=fac[i-1]*i%mod;
	inv[200000]=Q_P(fac[200000],mod-2);
	for(int i=200000;i>=1;i--)inv[i-1]=inv[i]*i%mod;
}
ll C(int n,int m){
	if(n<m)return 0;if(m==0||m==n)return 1;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int main(){
	n=read(),k=read(),init();
	for(int i=1;i<=n;i++){
		lsh[lxs++]=l[i]=read();
		lsh[lxs++]=r[i]=read();
	}
	sort(lsh,lsh+lxs);
	lxs=unique(lsh,lsh+lxs)-lsh;
	for(int i=1,L,R;i<=n;i++){
		L=lower_bound(lsh,lsh+lxs,l[i])-lsh;
		R=lower_bound(lsh,lsh+lxs,r[i])-lsh;
		cnt[L<<1]++,cnt[R<<1|1]--;
	}
	lxs<<=1;ll sum=0,c;
	for(int i=0;i<lxs;i++){
		sum+=cnt[i],c=C(sum,k);//cout<<i<<" "<<sum<<" "<<c<<" "<<lsh[(i+1)>>1]<<" "<<lsh[(i-1)>>1]<<endl;
		if(i&1) ans=(ans+c*(lsh[(i+1)>>1]-1-lsh[(i-1)>>1]))%mod;
		else	ans=(ans+c)%mod;
	}
	printf("%lld\n", ans);
	return 0;
}
