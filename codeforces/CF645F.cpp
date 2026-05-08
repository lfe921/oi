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
int fac[1000005],inv[1000005];
ll C(int n,int m){return n<m?0:(ll)fac[n]*inv[m]%mod*inv[n-m]%mod;}
ll Q_P(ll x,int y){ll ret=1;for(;y;y>>=1,x=x*x%mod)if(y&1)ret=ret*x%mod;return ret;}
int prime[100005],pcnt,mu[1000005];
bool noprime[1000005];
int head[1000005],eot;
struct edge{
	int t,nxt;
}e[15000005];//an edge from u to v -> v is a Ô¼Êý of u 
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
ll g[1000005];
void init(){
	fac[0]=1,mu[1]=1;
	for(int i=1;i<=1000000;i++)fac[i]=(ll)fac[i-1]*i%mod;
	inv[1000000]=Q_P(fac[1000000],mod-2);
	for(int i=1000000;i>=1;i--)inv[i-1]=(ll)inv[i]*i%mod;
	for(int i=2;i<=1000000;i++){
		if(!noprime[i])prime[++pcnt]=i,mu[i]=-1;
		for(int j=1;j<=pcnt&&i*prime[j]<=1000000;j++){
			noprime[i*prime[j]]=1;
			if(i%prime[j]==0){mu[i*prime[j]]=0;break;}
			mu[i*prime[j]]=-mu[i];
		}
	}
	for(int i=1;i<=1000000;i++)
		for(int j=i;j<=1000000;j+=i){
			add(j,i);
			g[j]=(g[j]+(ll)mu[i]*(j/i)%mod+mod)%mod;
		}
}
int n,k,q,a[100005],cnt[1000005];
ll F[1000005],f[1000005],ans;
int main(){
	init(),n=read(),k=read(),q=read();
	for(int i=1;i<=n;i++){
		a[i]=read();
		for(int j=head[a[i]];j;j=e[j].nxt)
			cnt[e[j].t]++;
	}
	for(int i=1;i<=1000000;i++)F[i]=C(cnt[i],k);
	for(int i=1;i<=1000000;i++){
		for(int j=i;j<=1000000;j+=i)
			f[i]=(f[i]+F[j]*mu[j/i]%mod+mod)%mod;
		ans=(ans+f[i]*i)%mod;
	}
	for(int tmp;q--;printf("%lld\n", ans)){
		tmp=read();ll Tmp;
		for(int i=head[tmp];i;i=e[i].nxt){
			Tmp=(C(cnt[e[i].t]+1,k)-C(cnt[e[i].t],k)+mod)%mod;
			ans=(ans+Tmp*g[e[i].t])%mod,cnt[e[i].t]++;
		}
	}
	return 0;
}
