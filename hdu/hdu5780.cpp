//https://www.cnblogs.com/shuguangzw/p/5722965.html
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline ll read() {
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll x,n,ans,phi[1000005],sum[1000005];
void init(){
	phi[1]=1;
	for(int i=2;i<=1000000;i++)if(!phi[i])
		for(int j=i;j<=1000000;j+=i){
			if(!phi[j])phi[j]=j;
			phi[j]=phi[j]/i*(i-1);
		}
	for(int i=1;i<=1000000;i++)sum[i]=sum[i-1]+phi[i];
}
ll Q_P(ll x,ll y){
	ll ret=1;
	for(;y;y>>=1,x=(x*x)%mod)
		(y&1)?ret=(ret*x)%mod:0;
	return ret;

}
int main(){
//	freopen("test.in","r",stdin);
	init();
	for(int T=read();T--;){
		x=read(),n=read();int p1,p2;
		if(x==1){puts("0");continue;}
		ll inv=Q_P(x-1,mod-2);ans=0;
		for(p1=1;p1<=n;p1=p2+1){
			p2=n/(n/p1);//p1:n/d=p的左区间, p2:n/d=p的右区间.  
			ll _gcd=(2LL*sum[n/p1]-1)%mod;//最大公约数为n/i的数量. 
						//i=p1
			//printf("%lld ", _gcd);
			ll sigma=((Q_P(x,p2+1)-Q_P(x,p1)+mod)%mod*inv%mod-(p2-p1+1)+mod)%mod;// Σ((x^d)-1)
						//p2
			ans+=_gcd*sigma%mod;ans>mod?ans-=mod:0;
		}
		printf("%lld\n", ans);
	}
	return 0;
}
