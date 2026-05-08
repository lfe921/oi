//n^3 DP显然. 
//把f[i][j]作为用过了第i次一共取了j个数的最小值，转移方程显然就是 
//f[i][j]=min(f[i-1][j-k]+(sum[j]-sum[j-k])^2)	k=1..j
//初始化 f[0][0]=0	答案为 m*f[m][n]-sum[n]^2
/*关键:如何优化(显然斜率).  
设x>y,且j由x转移比y转移更优,则 f[i-1][x]+(sum[j]-sum[x])^2<f[i-1][y]+(sum[j]-sum[y])^2
化简得 (f[i-1][x]+sum[x]^2-(f[i-1][y]+sum[y]^2))/(sum[x]-sum[y])<2*sum[j]
裸斜率优化. 
*/
#include<bits/stdc++.h>
#define ll long long
#define _ 3005
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,q[_],hd,tl;
ll sum[_],f[_][_];
ll pw(ll x){return x*x;}
double calc(int i,int x,int y){
	return (double)((double)f[i-1][x]+pw(sum[x])-f[i-1][y]-pw(sum[y]))/((double)sum[x]-sum[y]);
}
int main(){
	n=read(),m=read();
	for(int i=1,x;i<=n;i++)
		x=read(),sum[i]=sum[i-1]+x;
	memset(f,0x3f,sizeof(f));f[0][0]=0;
	for(int i=1,j;i<=m;i++){
		for(hd=tl=j=1;j<=n;j++){
			for(;hd<tl&&calc(i,q[tl],q[tl-1])>calc(i,j,q[tl]);tl--);q[++tl]=j;
			for(;hd<tl&&calc(i,q[hd+1],q[hd])<(double)(sum[j]*2);hd++);
			f[i][j]=f[i-1][q[hd]]+pw(sum[j]-sum[q[hd]]);
		}
	}
	printf("%lld\n", m*f[m][n]-pw(sum[n]));
	return 0;
}
/*
5 2
1 2 5 8 6
*/
