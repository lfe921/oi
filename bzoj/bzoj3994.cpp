#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int prime[50005],pcnt;
ll mu[50005],summu[50005],f[500005],ans;
bool no_prime[50005];
void init(){
	mu[1]=summu[1]=1;
	for(int i=2;i<=50000;i++){
		if(!no_prime[i])prime[++pcnt]=i,mu[i]=-1;
		for(int j=1;j<=pcnt&&i*prime[j]<=50000;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){mu[i*prime[j]]=0;break;}
			mu[i*prime[j]]=-mu[i];
		}
		summu[i]=summu[i-1]+mu[i];
	}
	for(int i=1;i<=50000;i++)
		for(int j=1,k;j<=i;j=k+1)
			k=i/(i/j),f[i]+=(ll)(k-j+1)*(i/j);
}
int main(){
	init();int n,m;
	for(int T=read();T--;ans=0){
		n=read(),m=read();
		if(n>m)n^=m^=n^=m;
		for(int i=1,j;i<=n;i=j+1){
			j=min(n/(n/i),m/(m/i));
			ans+=(summu[j]-summu[i-1])*f[n/i]*f[m/i];
		}
		printf("%lld\n", ans);
	}
}
