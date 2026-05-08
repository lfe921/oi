//每次操作右端点一定是n 
#include<bits/stdc++.h>
using namespace std;
int c[6010][510];
int dp[10010][510];//前i位上升j 
int a[10010];
int n,m,ans,mx;
int lowbit(int x) {return x&(-x);}
void modify(int x,int y,int z) {
	for (int i=x; i<=mx+m; i+=lowbit(i))
		for (int j=y; j<=m+1; j+=lowbit(j))
			c[i][j]=max(c[i][j],z);
}
int query(int x,int y) {
	int ans=0;
	for (int i=x; i; i-=lowbit(i))
		for (int j=y; j; j-=lowbit(j))
			ans=max(ans,c[i][j]);
	return ans;
}
int main() {
	scanf("%d%d",&n,&m);
	for (int i=1; i<=n; i++) {
		scanf("%d",&a[i]);
		mx=max(mx,a[i]);
	}
	for (int i=1; i<=n; i++)
		for (int j=m; j>=0; j--) {
			dp[i][j]=query(a[i]+j,j+1)+1;
			ans=max(ans,dp[i][j]);
			modify(a[i]+j,j+1,dp[i][j]);
		}
	printf("%d\n",ans);
	return 0;
}
