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
int k,cnt[6];ll dp[16][16][16][16][16][6];
ll dfs(int n1,int n2,int n3,int n4,int n5,int last){
	if(dp[n1][n2][n3][n4][n5][last])
		return dp[n1][n2][n3][n4][n5][last];ll ret=0;
	if(n1)ret=(ret+(n1-(last==2))*dfs(n1-1,n2,n3,n4,n5+0,1))%mod;
	if(n2)ret=(ret+(n2-(last==3))*dfs(n1+1,n2-1,n3,n4,n5,2))%mod;
	if(n3)ret=(ret+(n3-(last==4))*dfs(n1,n2+1,n3-1,n4,n5,3))%mod;
	if(n4)ret=(ret+(n4-(last==5))*dfs(n1,n2,n3+1,n4-1,n5,4))%mod;
	if(n5)ret=(ret+(n5-(last==6))*dfs(n1,n2,n3,n4+1,n5-1,5))%mod;
	return dp[n1][n2][n3][n4][n5][last]=ret;
}
int main(){
//	freopen("test.in","r",stdin);
	k=read(),dp[1][0][0][0][0][1]=1;
	for(int i=1,c;i<=k;i++)c=read(),cnt[c]++;
	printf("%lld\n", dfs(cnt[1],cnt[2],cnt[3],cnt[4],cnt[5],0));
	return 0;
}
