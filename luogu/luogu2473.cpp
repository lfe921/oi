#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,f=1;  char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
	while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int n,k,need[110],x;//前驱状态 
double val[110],f[110][1<<16];
int main() {
	scanf("%d%d", &k, &n);
	for(int i=1; i<=n; i++) {
		scanf("%lf%d", &val[i], &x);
		while(x) 
			need[i]|=(1<<x-1),//状态压缩
			x=read();
	}
	for(int i=k; i; i--) {
		for(int mqzt=0; mqzt<=(1<<n)-1; mqzt++) { //目前状态 
			for(int j=1; j<=n; j++) {
				if((mqzt&need[j])==need[j]) {
					f[i][mqzt]+=max(f[i+1][mqzt]/*不取*/,f[i+1][mqzt|(1<<(j-1))]+val[j]/*取*/);
				} else {
					f[i][mqzt]+=f[i+1][mqzt];
				}
			}
			f[i][mqzt]/=(double)n;
		}
	}
	printf("%.6lf", f[1][0]);
	return 0;
}
