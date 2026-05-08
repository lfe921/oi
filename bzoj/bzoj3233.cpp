#include<bits/stdc++.h>
#define inf 1000000000
using namespace std;
int n,m,cnt,a[105],c[30005],f[100005]; bool vis[100005];
int work(int x,int y){
	int i,sum=0; for (i=1; i<=n; i++) sum+=a[i]%y/x; return sum;
}
int main(){
	scanf("%d",&n); int i,j,ans=inf;
	for (i=1; i<=n; i++){
		scanf("%d",&a[i]); m=max(m,a[i]);
	}
	for (i=2; i<=m; i++){
		if (!vis[i]) c[++cnt]=i;
		for (j=1; j<=cnt && i*c[j]<=m; j++){
			vis[i*c[j]]=1; if (!(i%c[j])) break;
		}
	}
	for (i=2; i<=m; i++) f[i]=inf; ans=inf;
	for (i=1; i<=m; i++){
		ans=min(ans,f[i]+work(i,inf));
		for (j=1; j<=cnt; j++){
			int k=i*c[j]; if (k>m) break;
			f[k]=min(f[k],f[i]+work(i,k));
		}
	}
	printf("%d\n",ans);
	return 0;
}
