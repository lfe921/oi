//dp[i][0] left   dp[i][1] right
//dp[i][2] both   dp[i][3] none
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
#define _ 1000005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,a[_],dp[_][5],ans[_];
bool ok(int k){
	memset(dp,-1,sizeof(dp));
	for(int i=1;i<=n+1;i++){
		if(i==1){dp[i][k]=1;continue;}
		if(dp[i-1][0]!=-1&&(a[i-1]<=2*a[i]))dp[i][0]=0;
		if(dp[i-1][3]!=-1&&((a[i-1]<=a[i])))dp[i][0]=3;
		if(dp[i-1][1]!=-1&&(a[i-1]*2>=a[i]))dp[i][1]=1;
		if(dp[i-1][2]!=-1&&((a[i-1])>=a[i]))dp[i][1]=2;
		if(dp[i-1][0]!=-1&&((a[i-1]<=a[i])))dp[i][2]=0;
		if(dp[i-1][3]!=-1&&(a[i-1]*2<=a[i]))dp[i][2]=3;
		if(dp[i-1][1]!=-1&&((a[i-1]>=a[i])))dp[i][3]=1;
		if(dp[i-1][2]!=-1&&(a[i-1]>=2*a[i]))dp[i][3]=2;
	}
	if(dp[n+1][k]==-1)return 0;
//	cout<<endl;
//	for(int i=0;i<4;i++){for(int j=1;j<=n+1;j++)cout<<dp[j][i]<<"	";cout<<endl;}
//	cout<<endl;
	for(int i=n+1;i>=1;i--){
		if(k==0)ans[i-1]=(i-1)%n+1;else 
		if(k==1)ans[i]=(i-1)%n+1;else 
		if(k==2)ans[i-1]=ans[i]=(i-1)%n+1;
		k=dp[i][k];
	}
	for(int i=1;i<=n-1;i++)printf("%d ", ans[i]);
	printf("%d\n", ans[n]);return 1;
}
int main(){
	n=read();
	for(int i=1;i<=n+1;i++)
		a[i]=(i<=n)?read():a[1];
	for(int i=0;i<4;i++)if(ok(i))return 0;
	return puts("NIE"),0;
}
