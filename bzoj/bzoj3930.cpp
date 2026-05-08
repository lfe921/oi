//https://www.cnblogs.com/iwtwiioi/p/4986316.html
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int Q_P(int a,int b){
	int ret=1;a%=mod;
	for(;b;b>>=1,a=(ll)a*a%mod)
		if(b&1)ret=(ll)ret*a%mod;
	return ret;
}
int n,k,L,R,mx,d[100005],op;
int main(){
//	freopen("test.in","r",stdin);
	n=read(),k=read(),L=read(),R=read();
	op=L<=k&&k<=R,L=(L-1)/k,R=R/k,mx=R-L;
	for(int i=mx;i>=1;i--){
		ll l=L/i,r=R/i,len=r-l;
		if(l<r){
			d[i]=(Q_P(len,n)-len+mod)%mod;//-len:剪掉n个数相同的方案.  
			for(int j=i+i;j<=mx;j+=i)d[i]=(d[i]-d[j]+mod)%mod;
		}
	}
	printf("%d\n", d[1]+op);
	return 0;
}
