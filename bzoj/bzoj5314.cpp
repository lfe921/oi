#include<bits/stdc++.h>
#define mod 1000000007
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,K,eot,head[100005];
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int siz[100005],f[100005][105][2][2],g[105][2][2];
inline void dfs(int x) {
	siz[x]=1;int sum=0;
	f[x][1][1][0]=f[x][0][0][0]=1;
	for(int i=head[x]; i; i=e[i].nxt) {
		if(siz[e[i].t])continue;dfs(e[i].t);
		for(int p=min(siz[x],K); p>=0; p--)
			for(int q=0; q<2; q++)for(int k=0; k<2; k++)
				g[p][q][k]=f[x][p][q][k],f[x][p][q][k]=0;
		for(int p=min(siz[x],K); p>=0; p--)
			for(int q=min(siz[e[i].t],K-p); q>=0; q--) {
				sum=(1ll*f[e[i].t][q][0][0]+f[e[i].t][q][0][1]+f[e[i].t][q][1][0]+f[e[i].t][q][1][1])%mod;
				f[x][p+q][0][0]=(f[x][p+q][0][0]+1ll*g[p][0][0]*f[e[i].t][q][0][1])%mod;
				f[x][p+q][0][1]=(f[x][p+q][0][1]+1ll*g[p][0][0]*f[e[i].t][q][1][1]+1ll*g[p][0][1]*(f[e[i].t][q][1][1]+f[e[i].t][q][0][1]))%mod;
				f[x][p+q][1][0]=(f[x][p+q][1][0]+1ll*g[p][1][0]*(f[e[i].t][q][0][0]+f[e[i].t][q][0][1]))%mod;
				f[x][p+q][1][1]=(f[x][p+q][1][1]+1ll*g[p][1][1]*sum+1ll*g[p][1][0]*(f[e[i].t][q][1][0]+f[e[i].t][q][1][1]))%mod;
			}
		siz[x]+=siz[e[i].t];
	}
}
int main(){
	n=read(),K=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1);
	printf("%d\n", (f[1][K][0][1]+f[1][K][1][1])%mod);
}
/*
5 3
1 2
2 3
3 4
4 5
*/
