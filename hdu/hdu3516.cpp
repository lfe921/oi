//https://blog.csdn.net/yskyskyer123/article/details/52750034
#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,dp[1005][1005],s[1005][1005];
struct point{
	int x,y;
}p[1005];
int main(){
//	freopen("test.in","r",stdin);
	while(scanf("%d", &n)!=EOF){
		for(int i=1;i<=n;i++)p[i].x=read(),p[i].y=read();
		for(int i=1;i<=n;i++)dp[i][i]=0,s[i][i]=i;
		for(int len=1,tmp;len<n;len++){
			for(int l=1,r;l<=n-len;l++){
				r=l+len,dp[l][r]=1000000000;
				for(int i=s[l][r-1];i<=min(s[l+1][r],r-1);i++){
					tmp=dp[l][i]+dp[i+1][r]+p[i+1].x-p[l].x+p[i].y-p[r].y;
					tmp<=dp[l][r]?dp[l][r]=tmp,s[l][r]=i:0;
				}
			}
		}
		printf("%d\n", dp[1][n]);
	}
	return 0;
}
