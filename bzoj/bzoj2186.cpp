#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int mod,pcnt,jc[10000005],prime[1000005],_[10000005];
bool no_prime[10000005];
void exgcd(int a,int b,int &x,int &y){
	if(b==0){x=1,y=0;return;}
	exgcd(b,a%b,y,x);y-=a/b*x;
}
int inv(int x){
	int a,b;exgcd(x,mod,a,b);return (a%mod+mod)%mod;
}
/*
欧几里德扩展 是用来解决  ax + by = gcd(a,b)这样的等式。
这时候取  b = MOD, 你可以写成这样  ax = gcd(a,b) - by
推导出 a*x % MOD = gcd(a,b) %MOD
所以只要  gcd(a,b) % MOD === 1时,就可以使用这条来求a的逆元
*/
void init(){
	jc[1]=_[1]=1;
	for(int i=2;i<=10000000;i++){
		if(!no_prime[i]){
			prime[++pcnt]=i;
			_[i]=(int)((ll)_[i-1]*(i-1)%mod*inv(i)%mod);
		}
		else _[i]=_[i-1];
		for(int j=1;j<=pcnt&&i*prime[j]<=10000000;j++){
			no_prime[i*prime[j]]=1;if(i%prime[j]==0)break;
		}
		jc[i]=(ll)jc[i-1]*i%mod;
	}
}
int main(){
//	freopen("test.in","r",stdin);
	int T=read();mod=read();init();
	for(int n,m;T--;){
		n=read(),m=read();
		printf("%lld\n", (ll)jc[n]*_[m]%mod);
	}
	return 0;
}
