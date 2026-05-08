#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll Q_P(ll x,int y){if(y<0)return 0;
ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;}
int n,cnt[1000005];
int Pr[100000],pcnt,mu[1000005];
bool Np[1000005];
void init(){
	for(int i=2;i<=1000000;i++){
		if(!Np[i])Pr[++pcnt]=i,mu[i]=-1;
		for(int j=1;j<=pcnt&&i*Pr[j]<=1000000;j++){
			Np[i*Pr[j]]=1;if(i%Pr[j]==0)break;mu[i*Pr[j]]=-mu[i];
		}
	}
}
ll f[1000005],ans,tmp;
int main(){
	n=read(),mu[1]=1,init();
	for(int i=1;i<=n;i++)tmp=read(),cnt[tmp]++;
	for(int i=2;i<=1000000;f[i]=f[i]*Q_P(2,f[i]-1)%mod,i++)
		{for(int j=i;j<=1000000;j+=i)f[i]=(f[i]+cnt[j]);f[i]%=mod;}
	for(int d=2,j;d<=1000000;d++){
		for(tmp=0,j=d;j<=1000000;j+=d)tmp+=mu[j/d]*f[j];
		tmp%=mod,ans=(ans+(ll)d*tmp)%mod;
	}
	printf("%lld\n", ans);
	return 0;
}
