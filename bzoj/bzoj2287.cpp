#include<bits/stdc++.h>
#define ll long long
using namespace std;
int n,m,a[2002];
ll f[2002][2002],c[2002][2002];
void dp() {
	f[0][0]=1;
	for(int i=1; i<=n; i++){
		for(int j=0; j<=m; j++) {
			f[i][j]=(f[i][j]+f[i-1][j])%10;
			if(j>=a[i]) f[i][j]=(f[i][j]+f[i-1][j-a[i]])%10;
		}
	}
	for(int i=1; i<=n; i++) {
		for(int j=0; j<=m; j++) {
			if(j<a[i]) c[i][j]=f[n][j];
			else c[i][j]=(f[n][j]-c[i][j-a[i]]+10)%10;
			if(j>0) printf("%lld",c[i][j]);
		}
		printf("\n");
	}
}
int main() {
	scanf("%d%d",&n,&m);
	for(int i=1; i<=n; i++)
		scanf("%d",&a[i]);
	dp();
	return 0;
}
