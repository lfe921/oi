/*
设f[i]表示长度为i的不下降子序列的个数. 
考虑容斥，对于长度为i的子序列，如果操作不合法，那么之前一定是一个长度为i+1的子序列. 
		 n
所以答案=∑(f[i]×(n-i)! - f[i+1]×(n-i-1)!×(i+1)). 
		i=1
时间复杂度O(n2log?n).  
*/
#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[2005],b[2005],c[2005][2005];
int jc[2005],dp[2005][2005],f[2005],ans;
void _(int &x,int y){x+=y;if(x>mod)x-=mod;}
void __(int &x,int y){x+=mod-y;if(x>mod)x-=mod;}
void mdf(int x,int v,int vv){
	for(int i=x;i<=n;i+=(i&-i))_(c[i][vv],v);
}
int ask(int x,int vv){
	int ret=0;for(;x;x-=(x&-x))_(ret,c[x][vv]);return ret;
}
int main(){
	n=read(),jc[0]=jc[1]=1;
	for(int i=1;i<=n;i++)a[i]=read(),b[i]=a[i];
	for(int i=2;i<=n;i++)jc[i]=(1LL*jc[i-1]*i)%mod;
	sort(b+1,b+1+n);m=unique(b+1,b+1+n)-b-1;
	for(int i=1;i<=n;i++)
		a[i]=lower_bound(b+1,b+1+m,a[i])-b;
	mdf(1,1,0);
	for(int i=1;i<=n;i++)for(int j=i;j>=1;j--){
		dp[i][j]=ask(a[i],j-1);
		mdf(a[i],dp[i][j],j);
		_(f[j],dp[i][j]);
	}
	for(int i=1;i<=n;i++){
		_(ans,1LL*jc[n-i]*f[i]%mod);
		if(i!=n)__(ans,1LL*jc[n-i-1]*f[i+1]%mod*(i+1)%mod);
	}
	printf("%d\n", ans);
	return 0;
}
