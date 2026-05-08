#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<cmath>
using namespace std;
int n,a[201],f[201][201],sum[201];
int minn=9999999;
void pu1(){
		for(int i=1; i<=n*2; ++i) {
		for(int j=1; j<=n*2; ++j)
			f[i][j]=9999999;
		f[i][i]=0;
	}
	for(int i=n*2-1; i>=1; --i)
		for(int j=i+1; j<=n*2; ++j)
			for(int k=i; k<=j; ++k)
				f[i][j]=min(f[i][j],f[i][k]+f[k+1][j]+sum[j]-sum[i-1]);
	for(int i=1; i<=n; ++i)
		if(f[i][i+n-1]<minn) minn=f[i][i+n-1];
	cout<<minn<<endl;
}
void pu2(){
	int maxn=0;
	for(int i=1; i<=n*2; ++i) {
		for(int j=1; j<=n*2; ++j)
			f[i][j]=-9999999;
		f[i][i]=0;
	}
	for(int i=n*2-1; i>=1; --i)
		for(int j=i+1; j<=n*2; ++j)
			for(int k=i; k<j; ++k)
				f[i][j]=max(f[i][j],f[i][k]+f[k+1][j]+sum[j]-sum[i-1]);
	for(int i=1; i<=n; ++i)
		if(f[i][i+n-1]>maxn)
			maxn=f[i][i+n-1];
	cout<<maxn;
}
int main() {
	cin>>n;
	for(int i=1;i<=n;i++)
		scanf("%d", &a[i]);
	for(int i=n+1;i<=2*n;i++)
		a[i]=a[i-n];
	memset(sum,0,sizeof(sum));
	for(int i=1; i<=n*2; ++i)
		sum[i]=sum[i-1]+a[i];
	pu1();
	pu2();
	return 0;
}
