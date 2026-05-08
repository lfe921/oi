#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int prime[50005],pcnt,mu[500005],sum[500005];
bool not_prime[500005];long long ans;
void init(){
	mu[1]=1,not_prime[1]=1;
	for(int i=2;i<=500000;i++){
		if(!not_prime[i]){
			prime[++pcnt]=i,mu[i]=-1;
		}
		for(int j=1;j<=pcnt&&i*prime[j]<=500000;j++){
		//	if(i==179)cout<<"wxh ak ioi "<<j<<" "<<pcnt<<" "<<i<<" "<<prime[j]<<" "<<i*prime[j]<<endl;
			not_prime[i*prime[j]]=1;
			mu[i*prime[j]]=-mu[i];
			if(!(i%prime[j])){
				mu[i*prime[j]]=0;break;
			}
		}
	//	cout<<"Wxh says you are right on "<<i<<endl;
	}
	for(int i=1;i<=500000;i++)
		sum[i]=sum[i-1]+mu[i];
}
int main(){
	init();int a,b,d,c;
	for(int T=read();T--;ans=0){
		a=read(),b=read(),d=read();
		a/=d,b/=d,c=min(a,b);
		for(int i=1;i<=c;i=min(a/(a/i),b/(b/i))+1){
			ans+=(long long)(sum[min(a/(a/i),b/(b/i))]-sum[i-1])*(a/i)*(b/i);
		}
		printf("%lld\n", ans);
	}
}
