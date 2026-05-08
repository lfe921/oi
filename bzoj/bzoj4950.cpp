#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())(fu|=(ch=='-'));
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[105][105],mxh[105],mxl[105];
long long ans;
int head[105],eot;
struct edge{
	int t,nxt;
}e[10005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
int match[105];bool vis[105];
int find(int x){
	for(int i=head[x];i;i=e[i].nxt)if(!vis[e[i].t]){
		vis[e[i].t]=1;if(!match[e[i].t]||find(match[e[i].t]))
			{match[e[i].t]=x;return 1;}
	}
	return 0;
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
		a[i][j]=read()-1;if(~a[i][j])ans+=a[i][j];
		mxh[i]=max(mxh[i],a[i][j]),mxl[j]=max(mxl[j],a[i][j]);
	}
	for(int i=1;i<=n;i++)if(~mxh[i])ans-=mxh[i];
	for(int i=1;i<=m;i++)if(~mxl[i])ans-=mxl[i];
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)
		if(mxh[i]==mxl[j]&&(~a[i][j]))add(i,j);
	for(int i=1;i<=n;i++){
		memset(vis,0,sizeof(vis));
		if(find(i))ans+=mxh[i];
	}
	printf("%lld\n", ans);
	return 0;
}
