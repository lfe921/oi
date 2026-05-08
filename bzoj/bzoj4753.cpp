#include<bits/stdc++.h>
#define ll long long
#define inf 1e20
#define eps 1e-5
#define maxn 2505
#define foor(aa,bb,cc) for(int aa=bb;aa<=cc;aa++)
using namespace std;
int k,n,head[maxn],tot,r[maxn];
double f[maxn][maxn],s[maxn],p[maxn],d[maxn];
//f(i,j)表示在dfs序序列上做了前i个点，已经选择了j个人的最大权值和 
struct edge{
	int t,nxt;
}e[maxn*4];
void add(int u,int v){
	e[++tot].nxt=head[u];
	e[tot].t=v;
	head[u]=tot;
}
int cnt,in[maxn],out[maxn];//out:跳过子树  
void dfs(int x){
	in[x]=cnt++;
	for(int i=head[x];i;i=e[i].nxt)dfs(e[i].t);
	out[in[x]]=cnt;
}
main(){
	scanf("%d%d", &k, &n);
	foor(i,1,n){
		scanf("%lf%lf%d", &s[i], &p[i], &r[i]);
		add(r[i],i);
	}
	dfs(0);double l=0.0,r=10000.0;
	while(l+eps<=r){
		double mid=(l+r)/2.0;
		foor(i,1,n)d[in[i]]=p[i]-mid*s[i];
		foor(i,1,n+1)foor(j,0,k+1)f[i][j]=-inf;
		foor(i,0,n)foor(j,0,min(i,k+1)){
			if(f[i+1][j+1]<f[i][j]+d[i])f[i+1][j+1]=f[i][j]+d[i];
			//那么如果这个点选f(i,j) --> f(i+1,j+1)
			f[out[i]][j]=max(f[out[i]][j],f[i][j]);
			//如果不选f(i,j) --> f(i+sizei,j)（表示跳过子树转移） 
		}
		if(f[n+1][k+1]>=eps)l=mid;
		else r=mid;
	}
	printf("%.3lf\n", l);
	return 0;
}
