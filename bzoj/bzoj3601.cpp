//https://www.cnblogs.com/owenyu/p/6724695.html
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
#define swap(a,b) a^=b^=a^=b
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll g[105][105];
ll Q_P(ll x,ll y){
	ll ret=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
void del(ll &x,ll y){x=(x-y)%mod+mod;if(x>mod)x-=mod;}
void gauss(int n){
	for(int i=1;i<n;i++){
		if(!g[i][i]){
			for(int j=i+1;j<=n;j++)if(g[j][i]){
				for(int k=1;k<=n+1;k++)swap(g[i][k],g[j][k]);
				break;
			}
		}
		ll inv=Q_P(g[i][i],mod-2);
		for(int j=i+1;j<=n;j++)if(g[j][i]){
			ll bei=inv*g[j][i]%mod;
			for(int k=1;k<=n+1;k++)
				del(g[j][k],g[i][k]*bei%mod);
		}
	}
	for(int i=n;i>1;i--){
	//	if(!g[i][i]){
	//		for(int j=i-1;j>=1;j--)if(g[j][i]){
	//			for(int k=1;k<=n+1;k++)swap(g[j][k],g[i][k]);
	//			break;
	//		}
	//	}
		ll inv=Q_P(g[i][i],mod-2);
		for(int j=i-1;j>=1;j--)if(g[j][i]){
			ll bei=inv*g[j][i]%mod;
			for(int k=1;k<=n+1;k++)
				del(g[j][k],g[i][k]*bei%mod);
		}
	}
}
int d,w;
ll p[1005],s[1005],a[105],ans;
int main(){
//	freopen("test.in","r",stdin);
	d=read(),w=read();ll sum=0,tmp,Tmp;
	for(int i=1;i<=w;i++)p[i]=read(),s[i]=read();
	for(int i=1;i<=d+1;i++){
		sum=(sum+Q_P(i,d))%mod,tmp=1;
		for(int j=1;j<=d+1;j++)tmp=(tmp*i)%mod,g[i][j]=tmp;
		g[i][d+2]=sum;
	}
	gauss(d+1);
	for(int i=1;i<=d+1;i++)
		a[i]=(g[i][d+2]*Q_P(g[i][i],mod-2))%mod;
	for(int i=1;i<=d+1;i++){
		tmp=1;
		for(int j=1;j<=w;j++){
			Tmp=(Q_P(p[j],s[j]*i)-Q_P(p[j],s[j]*i+d-i)+mod)%mod;
			tmp=(tmp*Tmp)%mod;
		}
		ans=(ans+a[i]*tmp%mod)%mod;
	}
	printf("%lld\n", ans);
	return 0;
}
