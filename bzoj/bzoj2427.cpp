#include<bits/stdc++.h>
#define maxn 1005
using namespace std;
inline int read(){
	int x=0,f=1;  char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
	while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
struct edge {
	int t,nxt;
} e[maxn*4];
int head[maxn],edgenum;
void adde(int u,int v) {
	e[++edgenum].nxt=head[u];
	e[edgenum].t=v;
	head[u]=edgenum;
}
int q[maxn],n,m;
int low[maxn],dfn[maxn],dfs_clock;
int scc[maxn],cnt,top,vis[maxn];
int v[maxn],w[maxn],cv[maxn],cw[maxn];//cntv  cntw
void tarjan(int arr) {
	low[arr]=dfn[arr]=++dfs_clock;
	q[++top]=arr;vis[arr]=1;
	for(int i=head[arr]; i; i=e[i].nxt) {
		if(!dfn[e[i].t]) {
			tarjan(e[i].t);
			low[arr]=min(low[arr],low[e[i].t]);
		} else if(vis[e[i].t]) low[arr]=min(low[arr],dfn[e[i].t]);
	}
	if(dfn[arr]==low[arr]) {
		cnt++;int tmp;
		do {
			tmp=q[top--];
			scc[tmp]=cnt;
			cv[cnt]+=v[tmp];
			cw[cnt]+=w[tmp];
			vis[tmp]=0;
		} while(tmp!=arr);
	}
}
struct Edge{
	int t,nxt;
}ed[maxn*4];
int _head[maxn],in[maxn];
void addedge(int u,int v){
	in[v]++;
	ed[++edgenum].nxt=_head[u];
	ed[edgenum].t=v;
	_head[u]=edgenum;
}
void init(){
	edgenum=0;
    for(int i=1;i<=n;i++)
        for(int j=head[i];j;j=e[j].nxt)
            if(scc[i]!=scc[e[j].t]) addedge(scc[i],scc[e[j].t]);
}
int f[maxn][maxn];
void dp(int x){
	for(int i=_head[x];i;i=ed[i].nxt){
		dp(ed[i].t);
		for(int j=m-cw[x];j>=0;j--){
			for(int k=0;k<=j;k++){
				f[x][j]=max(f[x][j],f[x][k]+f[ed[i].t][j-k]);
			}
		}
	}
	for(int i=m;i>=0;i--){
		if(i>=cw[x])f[x][i]=f[x][i-cw[x]]+cv[x];
		else f[x][i]=0;
	}
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)w[i]=read();
	for(int i=1;i<=n;i++)v[i]=read();
	for(int i=1;i<=n;i++){
		int x=read();if(x)adde(x,i);
	}
	for(int i=1;i<=n;i++)
		if(!dfn[i])tarjan(i);
	init();
    for(int i=1;i<=cnt;i++){
        if(!in[i]) addedge(cnt+1,i);
    }
	int cntt=cnt+1;
	dp(cntt);
	printf("%d\n", f[cntt][m]);
	return 0;
}
/*
3 10
5 5 6
2 3 4
0 1 1
*/
