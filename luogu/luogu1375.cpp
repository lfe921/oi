//多边形分解成三角形
#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
long long n,h[100005],inv[100005];
int main(){
	scanf("%lld", &n);
	h[1]=1;inv[0]=inv[1]=1;
	for(int i=2;i<=n+1;i++)
	inv[i]=(-(mod/i)*inv[mod%i])%mod,(inv[i]+=mod)%=mod;
	for(int i=2;i<=n;i++)
	h[i]=((long long)h[i-1]*(4*i-2)%mod*inv[i+1])%mod,(h[i]+=mod)%=mod;
	//cout<<h[2]<<endl;
	printf("%lld\n", h[n]);
	return 0;
}
