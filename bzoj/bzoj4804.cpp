#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,prime[1000005],pcnt;
ll phi[10000005],sumphi[10000005],ans;
bool no_prime[10000005];
void init(){
	no_prime[1]=1,phi[1]=sumphi[1]=1;
	for(int i=2;i<=10000000;i++){
		if(!no_prime[i])prime[++pcnt]=i,phi[i]=i-1;
		for(int j=1;j<=pcnt&&i*prime[j]<=10000000;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){phi[i*prime[j]]=phi[i]*prime[j];break;}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
		sumphi[i]=sumphi[i-1]+phi[i];
	}
}
int main(){
//	freopen("test.in","r",stdin);
	init();
	for(int T=read();T--;){
		n=read(),ans=0;
		for(int i=1,j;i<=n;i=j+1){
			j=n/(n/i);
			ans=ans+sumphi[n/i]*(sumphi[j]-sumphi[i-1]);
		}
		ans=(ans<<1LL)-sumphi[n];
		printf("%lld\n", ans);
	}
	return 0;
}
