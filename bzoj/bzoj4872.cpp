#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define mod 100003
#define ll long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
//易知每个开关都不能被其它的开关组所替代，且每个开关只会影响它和编号比它小的灯。
//于是可以从大到小循环一遍，如果一个灯是亮着的，那么把它关闭，把它约数的状态反转，并把num++。
//即最终有num个正确选择
int n,k,a[100005];
ll dp[100005],all,ans;//dp[i]:从还有i步正确的步数就走完到还有(i-1)步正确的步数就走完的期望步数.  
//dp[i]=i/n+(1-i/n)*(1+dp[i+1]+dp[i])
void init(){
	for(int now=n;now>=1;now--){
		if(a[now]){
			for(int i=1;i<=sqrt(now);i++){
				if((now/i)*i==now){
					a[i]^=1;
					if(i*i!=now)a[now/i]^=1;
				}
			}
			a[now]=0,all++;
		}
	}
}
ll q_p(ll x,ll y){
	ll ret=1;
	while(y){
		if(y&1)(ret*=x)%=mod;
		(x*=x)%=mod,y>>=1;
	}
	return ret;
}
void DP(){
	dp[n+1]=0;
	for(int i=n;i>=1;i--){
		dp[i]=((n-i)*dp[i+1]%mod+n)%mod*q_p(i,mod-2)%mod;
	}
}
int main(){
	n=read(),k=read();
	rep(i,1,n)a[i]=read();
	init();
	ans=all;
	if(k<all){
		DP();ans=k;
		for(int i=all;i>k;i--){
			(ans+=dp[i])%=mod;
		}
	}
	rep(i,1,n)(ans*=i)%=mod;
	printf("%lld\n", ans);
	return 0;
}
