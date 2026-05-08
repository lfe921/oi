#include<bits/stdc++.h>
#define ll long long
#define mod 65537
#define rep(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,m;
namespace Subtask1{
	ll f[505],M;//f[i]表示n=i时的答案. 
	struct Matrix{
		ll a[505][505];
		void reset(){rep(i,1,M)rep(j,1,M)a[i][j]=0;}
		inline Matrix operator * (const Matrix &B) const {
			Matrix ret;ret.reset();
			rep(i,1,M)rep(k,1,M)if(a[i][k])rep(j,1,M)
				ret.a[i][j]+=a[i][k]*B.a[k][j];
			rep(i,1,M)rep(j,1,M)ret.a[i][j]%=mod;return ret;
		}
		friend Matrix operator ^ (Matrix a,ll y) {
			Matrix ret;ret.reset();rep(i,1,M)ret.a[i][i]=1;
			for(;y;y>>=1,a=a*a)if(y&1)ret=ret*a;return ret;
		}
	}init,change;
	void solve(){
		f[0]=1,M=m+1;for(int i=1;i<m;i++)
			f[i]=f[i-1]<<1LL,f[i]=f[i]<mod?f[i]:f[i]-mod;
		if(n<m){printf("%lld\n", f[n]);return;}
		init.reset();
		rep(i,1,M)init.a[1][i]=(i==1?1:f[i-2]);
		rep(i,1,m)change.a[i+1][i]=1;
		change.a[1][M]=mod-1,change.a[M][M]=2;
		printf("%lld\n", (init*(change^(n-m+1))).a[1][M]);
	}
}
namespace Subtask2{
	int fac[65550],inv[65550],_2[65550];
	int Q_P(ll x,int y){ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;}
	int max0(int x){return x<0?x+mod:x;}
	ll c(int n,int m){return n<m?0:1LL*fac[n]*inv[m]%mod*inv[n-m]%mod;}
	ll C(ll n,ll m){return m?1LL*C(n/mod,m/mod)*c(n%mod,m%mod)%mod:1LL;}
	int get(ll x){
		ll ret=0;
		for(int i=0,up=x/(m+1);i<=up;i++)
			ret=(ret+((i&1)?-1LL:1LL)*_2[(x-(m+1)*i)&31]*C(x-i*m,i)%mod)%mod;
		return max0(ret);
	}
	void solve(){
		fac[0]=_2[0]=1;for(int i=1;i<mod;i++)
			_2[i]=_2[i-1]<<1,_2[i]=_2[i]<mod?_2[i]:_2[i]-mod;
		for(int i=1;i<=65536;i++)fac[i]=1LL*fac[i-1]*i%mod;
		inv[65536]=Q_P(fac[65536],mod-2);
		for(int i=65536;i>=1;i--)inv[i-1]=1LL*inv[i]*i%mod;
		printf("%d\n", max0(get(n+1)-get(n)));
	}
}
namespace Subtask3{
	int a[3005],b[3005],c[6005];
	inline void add(int &x,int y){x+=y;x=x<mod?x:x-mod;}
	void mul(int *a,int *b){
		memset(c,0,sizeof(c));
		for(int i=0;i<m;i++)if(a[i])
			for(int j=0;j<m;j++)add(c[i+j],1LL*a[i]*b[j]%mod);
		for(int i=(m-1)<<1;i>=m;i--)if(c[i])
			for(int j=1;j<=m;j++)add(c[i-j],c[i]);
		for(int i=0;i<m;i++)a[i]=c[i];
	}
	void solve(){
		n+=m+1,a[0]=b[1]=1;
		for(;n;n>>=1,mul(b,b))if(n&1)mul(a,b);
		printf("%d\n", a[0]);
	}
}
int main(){
	n=read(),m=read();
	if(m<=200)Subtask1::solve();
	else if(m<=3000)Subtask3::solve();
	else Subtask2::solve();
	return 0;
}
