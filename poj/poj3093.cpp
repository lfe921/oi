#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,v,ans,a[1005],sum[1005],f[1005];
int main(){
	int T=read();f[0]=1;
	for(int cas=1;cas<=T;cas++){
		n=read(),v=read(),ans=0;
		for(int i=1;i<=n;i++)
			a[i]=read(),f[i]=0;
		sort(a+1,a+1+n);
		for(int i=1;i<=n;i++)
			sum[i]=sum[i-1]+a[i];
		if(w[1]>v){printf("%d 0\n", cas);continue;}
		for(int i=n,need=v-sum[i-1];i>=1;i--,need=v-sum[i-1]){
			for(int j=max(0,need-a[i]+1);j<=need;j++)ans+=f[j];
			for(int j=v;j>=a[i];j--)f[j]+=f[j-a[i]];
		}
		printf("%d %d\n", cas, ans);
	}
	return 0;
}
/*
2
6 25
8 9 8 7 16 5
30 250
1 2 3 4 5 6 7 8 9 10 11
12 13 14 15 16 17 18 19 20
21 22 23 24 25 26 27 28 29 30
*/
