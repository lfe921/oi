#include<bits/stdc++.h>
using namespace std;
int n,m,k,s1[105],s2[105],l,r;
int dp[105][15],f[105][105][15];
int main() {
	scanf("%d%d%d", &n, &m, &k);
	if(m==1) {
		for(int i=1; i<=n; i++) {
			scanf("%d", &l);
			s1[i]=s1[i-1]+l;
		}
		for(int i=1; i<=n; i++) {
			for(int j=1; j<=k; j++) {
				dp[i][j]=dp[i-1][j];
				for(int p=0; p<i; p++) {
					dp[i][j]=max(dp[i][j],dp[p][j-1]+s1[i]-s1[p]);
				}
			}
		}
		printf("%d\n", dp[n][k]);
	}
	else {
		for(int i=1;i<=n;i++){
			scanf("%d%d", &l, &r);
			s1[i]=s1[i-1]+l;s2[i]=s2[i-1]+r;
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				for(int p=1;p<=k;p++){
					f[i][j][p]=max(f[i-1][j][p],f[i][j-1][p]);
					for(int q=0;q<i;q++)
						f[i][j][p]=max(f[i][j][p],f[q][j][p-1]+s1[i]-s1[q]);
					for(int q=0;q<j;q++)
						f[i][j][p]=max(f[i][j][p],f[i][q][p-1]+s2[j]-s2[q]);
					if(i==j) for(int q=0;q<i;q++)
						f[i][j][p]=max(f[i][j][p],f[q][q][p-1]+s1[i]-s1[q]+s2[j]-s2[q]);
				}
			}
		}
		printf("%d\n", f[n][n][k]);
	}
	return 0;
}
