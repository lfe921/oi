#include<bits/stdc++.h>
#define db double
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,now=0;
double dp[2][5005];
int main(){
	n=read(),m=read();
	for(int i=0;i<=n;i++){
		dp[now][0]=(db)i*1.0;
		for(int j=0;j<=m;j++){
			dp[now][j]=max(0.00,1.0*(db)i/(db)(i+j)*(dp[now^1][j]+1.0)+1.0*(db)j/(db)(i+j)*(dp[now][j-1]-1.0));
		}
		now^=1;
	}
	int ans=(dp[now^1][m]*1000000);
	printf("%.6lf\n", (db)ans/1000000);
	return 0;
}
