#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int n,begin,mx,c[51];bool f[51][1005];
int main(){
	scanf("%d%d%d", &n, &begin, &mx);
	for(int i=1;i<=n;i++)scanf("%d", &c[i]);
	f[0][begin]=1;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=mx;j++){
			if(f[i-1][j]){
				if(j+c[i]<=mx)f[i][j+c[i]]=1;
				if(j-c[i]>=0)f[i][j-c[i]]=1;
			}
		}
	}
	int ans=-1;
	for(int i=1;i<=mx;i++)
		if(f[n][i])ans=max(ans,i);
	printf("%d\n", ans);
	return 0;
}
