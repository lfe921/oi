#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
int k,n,b[17],tmp;
double a[17],f[105][1<<17];
int main() {
	scanf("%d%d", &k, &n);
	for(int i=1;i<=n;i++){
		scanf("%lf", &a[i]);
		while(scanf("%d", &tmp)&&tmp!=0)
			b[i]|=(1<<(tmp-1));
	}
	for(int i=k;i>=1;i--){
		for(int j=0;j<(1<<n);j++){
			for(int p=1;p<=n;p++){
				if((j|b[p])==j)f[i][j]+=max(f[i+1][j],f[i+1][j|(1<<p-1)]+a[p])/n;
				else f[i][j]+=f[i+1][j]/n;
			}
		}
	}
	printf("%.6lf\n", f[1][0]);
	return 0;
}
