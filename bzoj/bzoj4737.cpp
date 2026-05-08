//有非负整数A、B，和素数p，A、B写成p进制为：A=a[n]a[n-1]...a[0]，B=b[n]b[n-1]...b[0]. 
//则组合数C(A,B)与C(a[n],b[n])×C(a[n-1],b[n-1])×...×C(a[0],b[0]) mod p同余. 
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
#define inv2 500000004
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll n,m,f[1005][2][2],a[1005],b[1005],an,bn,ans;
//f[i][0/1][0/1]表示第i位之前(n是否达到上界) (m是否达到上界) 的n>=m方案数，即不为0的方案数. 
//最后用总方案减去. 
ll syq(ll x){x%=mod;return x*(x+1)%mod*inv2%mod;}//随意取. 
int main(){
	for(int T=read(),k=read(),i;T--;){
		n=read(),m=read(),an=bn=0,memset(f,0,sizeof(f));
		memset(a,0,sizeof(a));memset(b,0,sizeof(b));
		ans=(syq(min(n,m)+1)+((m+1)%mod)*(max(n-m,0LL)%mod))%mod;
		for(;n;n/=k)a[++an]=n%k;for(;m;m/=k)b[++bn]=m%k;
		for(f[n=max(an,bn)][1][1]=1,i=n;i;i--){
			f[i-1][0][0]=(f[i-1][0][0]+f[i][0][0]*syq(k)%mod)%mod;
			f[i-1][0][0]=(f[i-1][0][0]+f[i][0][1]*((syq(b[i])+b[i]*(k-b[i])%mod)%mod)%mod)%mod;
			f[i-1][0][1]=(f[i-1][0][1]+f[i][0][1]*(k-b[i])%mod)%mod;
			f[i-1][0][0]=(f[i-1][0][0]+f[i][1][0]*syq(a[i])%mod)%mod;
			f[i-1][1][0]=(f[i-1][1][0]+f[i][1][0]*(a[i]+1)%mod)%mod;
			if(a[i]>=b[i]){
				f[i-1][0][0]=(f[i-1][0][0]+f[i][1][1]*((syq(b[i])+b[i]*(a[i]-b[i])%mod)%mod)%mod)%mod;
				f[i-1][0][1]=(f[i-1][0][1]+f[i][1][1]*(a[i]-b[i])%mod)%mod;
				f[i-1][1][0]=(f[i-1][1][0]+f[i][1][1]*b[i]%mod)%mod;
				f[i-1][1][1]=(f[i-1][1][1]+f[i][1][1])%mod;
			}
			else {
				f[i-1][0][0]=(f[i-1][0][0]+f[i][1][1]*syq(a[i])%mod)%mod;
				f[i-1][1][0]=(f[i-1][1][0]+f[i][1][1]*(a[i]+1)%mod)%mod;
			}
		}
		for(int i=0;i<2;i++)for(int j=0;j<2;j++)ans=(ans-f[0][i][j]+mod)%mod;
		printf("%lld\n", ans);
	}
	return 0;
}
