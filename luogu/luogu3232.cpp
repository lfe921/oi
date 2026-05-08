#include<bits/stdc++.h>
#define maxn 250000
using namespace std;
double a[505][505],x[505],w[maxn],ans;
void Gauss(int n,int m) {
	for(int i=1;i<m;i++) {int k=i;
		for(int j=i+1;j<=n;j++)
			if(fabs(a[k][i])<fabs(a[j][i]))k=j;//fabs:实数的绝对值  
		if(i!=k)for(int j=i;j<=m;j++)
				swap(a[i][j],a[k][j]);//用最大的来消元 
		for(int j=i+1;j<=n;j++) {
			double bizhi=a[j][i]/a[i][i];
			for(int k=i; k<=m; k++)a[j][k]-=a[i][k]*bizhi;
		}
	}
	for(int i=m-1;i;i--) {
		for(int j=i+1;j<m;j++)
			a[i][m]-=a[i][j]*x[j];
		x[i]=a[i][m]/a[i][i];
	}
}
int n,m,u[maxn],v[maxn],deg[505];
int main() {
	scanf("%d%d",&n,&m);
	for(int i=1; i<=m; i++) {
		scanf("%d%d",&u[i],&v[i]);
		deg[u[i]]++,deg[v[i]]++;
	}
	for(int i=1; i<n; i++)a[i][i]=-1; 
	for(int i=1; i<=m; i++) {
		a[u[i]][v[i]]+=1.0/deg[v[i]];
		a[v[i]][u[i]]+=1.0/deg[u[i]];
	}
	for(int i=1; i<=n; i++)a[n][i]=0;
	a[1][n+1]=-1,a[n][n]=1;
	Gauss(n,n+1);
	for(int i=1; i<=m; i++)
		w[i]=x[u[i]]/deg[u[i]]+x[v[i]]/deg[v[i]];
	sort(w+1,w+m+1);												
	for(int i=1; i<=m; i++)
		ans+=(m-i+1)*w[i];
	printf("%.3lf\n",ans);
	return 0;
}
