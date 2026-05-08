#include<bits/stdc++.h>
#define ll long long
#define mod 1000000061
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[100005],s[100005],sum[100005];
int stk[100005],top,l[100005],r[100005];
ll get1(int l,int r){
	return sum[r]-sum[max(0,l-1)];
}
ll calc(){
	ll ret=0;
	for(int i=1;i<=n;i++){
		ll l1=get1(l[i]-1,i-1),l0=(i-l[i]+1)-l1;
		ll r1=get1(i,r[i])    ,r0=(r[i]-i+1)-r1;
		ret=(ret+a[i]*(l1*r0%mod+l0*r1%mod)%mod)%mod;
	}
	return ret;
}
int main(){
	for(int T=read();T--;){
		n=read();ll ans=0;
		for(int i=1;i<=n;i++)
			a[i]=read(),s[i]=s[i-1]^a[i];
		a[0]=a[n+1]=2147483647;
		top=1,stk[top]=0;
		for(int i=1;i<=n;i++){
			for(;top&&a[stk[top]]<=a[i];top--);
			l[i]=stk[top]+1,stk[++top]=i;
		}
		top=1;stk[top]=n+1;
		for(int i=n;i>=1;i--){
			for(;top&&a[stk[top]]<a[i];top--);
			r[i]=stk[top]-1,stk[++top]=i;
		}
		for(int wei=0;wei<30;wei++){
			for(int i=1;i<=n;i++)
				sum[i]=sum[i-1]+((s[i]>>wei)&1);//为奇数的有多少个. 
		//	for(int i=1;i<=n;i++)cout<<sum[i]<<" ";cout<<endl;
		//	for(int i=1;i<=n;i++)cout<<l[i]<<" ";cout<<endl;
		//	for(int i=1;i<=n;i++)cout<<r[i]<<" ";cout<<endl;
		//	cout<<calc()<<endl;
			ans=(ans+calc()*(1LL<<wei)%mod)%mod;
		}
		printf("%lld\n", ans);
	}
	return 0;
}
