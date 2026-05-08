#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,head[25],eot,d[105][105];
struct edge{
	int t,nxt,w;
}e[805];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
bool ban[25][105],no[25],vis[25];
int dis[25];queue<int> q;
int spfa(){
	dis[1]=0,vis[1]=1,q.push(1);
	for(int x;!q.empty();vis[x]=0){
		x=q.front(),q.pop();
		for(int i=head[x];i;i=e[i].nxt)
			if(!no[e[i].t]&&dis[e[i].t]>dis[x]+e[i].w){
				dis[e[i].t]=dis[x]+e[i].w;
				if(!vis[e[i].t])vis[e[i].t]=1,q.push(e[i].t);
			}
	}
	return dis[m];
}
int dp[105];
int main() {
	n=read(),m=read(),k=read();
	for(int E=read(),i=1,u,v,w;i<=E;i++)
		u=read(),v=read(),w=read(),add(u,v,w);
	for(int M=read(),i=1,j,a,b,c;i<=M;i++)
		for(a=read(),b=read(),c=read(),j=b;j<=c;j++)ban[a][j]=1;
	for(int i=1;i<=n;i++)for(int j=i;j<=n;j++){
		for(int p=1;p<=m;p++)
			no[p]=vis[p]=0,dis[p]=0x3f3f3f3f;
		for(int p=1;p<=m;p++)
			for(int q=i;q<=j;q++)no[p]|=ban[p][q];
		d[i][j]=spfa(),d[i][j]=d[i][j]<0x3f3f3f3f?d[i][j]*(j-i+1):d[i][j];
	}
	for(int i=1;i<=n;i++)dp[i]=d[1][i];
	for(int i=2;i<=n;i++)for(int j=1;j<i;j++)
		dp[i]=min(dp[i],dp[j]+d[j+1][i]+k);
	printf("%d\n", dp[n]);
	return 0;
}
