/*
显然答案=总数-矩形个数. 
设f[i]表示周长为2i的方案数. 
那么如果左右都没有高度为1的,那么可以删掉最下边一行,为f[i-1]. 
如果左边或右边有高度为1的,那么可以删掉这一个,为f[i-1]*2. 
而如果左右都有高度为1的,那么可以删掉这两个,为f[i-2],这种情况会重复计算,应该减去. 
最后的状态转移方程即为f[i]=3*f[i-1]-f[i-2]. 
使用矩乘加速转移即可. 
*/
#include<bits/stdc++.h>
#define ll long long
#define mod 987654321LL
#define _ 2
using namespace std;
struct juzhen{
	ll a[_][_];
	juzhen() {memset(a,0,sizeof(a));}
	juzhen(int x) {memset(a,0,sizeof(a));for(int i=0;i<_;i++)a[i][i]=x;}
	juzhen operator * (const juzhen b) const {
		juzhen ans;
		for(int i=0;i<_;i++)for(int j=0;j<_;j++)for(int k=0;k<_;k++)
			ans.a[i][j]=(ans.a[i][j]+a[i][k]*b.a[k][j])%mod;
		return ans;
	}
	juzhen operator ^ (const ll b) const {
		juzhen x=*this,ans(1);
		for(ll y=b;y;y>>=1){
			if(y&1)ans=ans*x;x=x*x;
		}
		return ans;
	}
};
juzhen A,B;
int main(){
	A.a[0][0]=A.a[0][1]=1;
	B.a[0][1]=mod-1,B.a[1][0]=1,B.a[1][1]=3;
	for(ll n;~scanf("%lld", &n)&&n;){
		if(n&1||n==2){puts("0");continue;}
		printf("%lld\n", ((A*(B^(n/2-1))).a[0][0]-n/2+1+mod)%mod);
	}
	return 0;
}
