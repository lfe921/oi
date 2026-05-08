#include<bits/stdc++.h>
#define int unsigned long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
const int mod=7528443412579576937LL;
int Q_M(int x,int y){
	int ret=0;for(;y;y>>=1,x=(x<<1LL)%mod)
		if(y&1)ret=(ret+x)%mod;return ret;
}
int b,d,n,ans;
struct Matrix{
	int a[2][2];
	Matrix() {a[0][0]=a[0][1]=a[1][0]=a[1][1]=0;}
	inline void init() {a[0][0]=a[1][1]=1;}
	inline Matrix operator * (const Matrix &B) const {
		Matrix ret;for(int i=0;i<2;i++)
			for(int j=0;j<2;j++)for(int k=0;k<2;k++)
				(ret.a[i][j]+=Q_M(a[i][k],B.a[k][j]))%=mod;
		return ret;
	}
};
Matrix Q_P(Matrix a,int y){
	Matrix ret;ret.init();
	for(;y;y>>=1,a=a*a)if(y&1)ret=ret*a;
	return ret;
}
signed main(){
	b=read(),d=read(),n=read();
	if(n==0)return puts("1"),0;Matrix modify;
	modify.a[0][1]=1,modify.a[1][0]=(d-b*b)>>2LL,modify.a[1][1]=b;
	modify=Q_P(modify,n-1);//ÏÂÃæ:f[0]=2,f[1]=b. 
	ans=((modify.a[1][0]<<1LL)%mod+Q_M(modify.a[1][1],b))%mod;
	ans-=((!(n&1))&&d!=b*b),printf("%llu\n", ans);
	return 0;
}
