//https://blog.csdn.net/cdsszjj/article/details/80286239
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
#define mo(x) (x>mod?x-mod:x)
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,p,m,k,mnnk,x;
ll Q_P(ll x,ll y){
	ll ret=1;
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=(ll)ret*x%mod;
	return ret;
}
struct node{
	ll a,b;//dp[i]=a*x+b
	node(ll A=0,ll B=0):a(A),b(B) {}
	inline node operator + (const node &B) const {return node(mo(a+B.a),mo(b+B.b));}
	inline node operator - (const node &B) const {return node(mo(a-B.a+mod),mo(b-B.b+mod));}
	inline node operator * (const ll &B) const {return node((ll)a*B%mod,(ll)b*B%mod);}
}dp[1505],tmp;
ll f[1505],inv[1505],Inv,INV;
int main(){
//	freopen("test.in","r",stdin);
	inv[0]=inv[1]=1;
	for(ll i=2;i<=1501;i++)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
	for(ll T=read();T--;){
		n=read(),p=read(),m=read(),k=read(),mnnk=n>k?k:n;
		if(k==0){puts("-1");continue;}
		else if(m==0){
			if(k==1){puts("-1");continue;}
			ll ret=0;for(;p>0;p-=k,ret++)if(p<n)p++;
			printf("%lld\n", ret);continue; 
		}
		f[0]=Q_P((ll)m*Q_P(m+1,mod-2)%mod,k),Inv=Q_P(m,mod-2);
	//	cout<<m<<" "<<Q_P(m+1,mod-2)<<" "<<f[0]<<" "<<Inv<<endl;
		if(f[0]==1||f[0]==0){puts("-1");continue;}//f[0]=0 -> dp[i+1]*0=.... 
		for(ll i=1;i<=mnnk;i++)f[i]=(ll)f[i-1]*Inv%mod*(k-i+1)%mod*inv[i]%mod;
	//	for(ll i=1;i<=mnnk;i++)cout<<f[i]<<" ";cout<<endl;
		dp[0]=node(0,0),dp[1]=node(1,0),INV=Q_P(f[0],mod-2);
		for(ll i=2,mn,j;i<=n;dp[i]=dp[i]*INV,i++){
			dp[i]=node(dp[i-1].a,dp[i-1].b-1)*(m+1);
			for(j=1,mn=min(i,k);j<=mn;j++)dp[i]=dp[i]-dp[i-j]*f[j];
			for(j=0,mn=min(i-1,k);j<=mn;j++)dp[i]=dp[i]-dp[i-1-j]*f[j]*m;
		}
		tmp=node(0,1);
		for(ll j=1;j<=mnnk;j++)tmp=tmp+dp[n-j]*f[j];
		tmp=(tmp*Q_P(1-f[0]+mod,mod-2))-dp[n];//dp[n+1]
		if(tmp.a==0&&dp[p].a){puts("-1");continue;}//方程无解.  
		x=0;if(tmp.a)x=(ll)(mod-tmp.b)*Q_P(tmp.a,mod-2)%mod;
		printf("%lld\n", (((ll)dp[p].a*x+dp[p].b)%mod+mod)%mod);
	}
	return 0;
}
