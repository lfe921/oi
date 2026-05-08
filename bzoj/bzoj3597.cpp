//https://blog.csdn.net/fyy2603/article/details/79495623
#include<bits/stdc++.h>
#define db double
#define inf 0x3f3f3f3f
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[505],eot;
struct edge{
	int t,nxt;db w;
}e[6005];
void add(int u,int v,db w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
}
db dis[505];bool vis[505];
//spfaÅÐ¸º»·https://blog.csdn.net/wyh0410/article/details/53022155
bool dfs_spfa(int x){
	vis[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(dis[e[i].t]>dis[x]+e[i].w){
			dis[e[i].t]=dis[x]+e[i].w;
			if(vis[e[i].t])return 1;
			if(dfs_spfa(e[i].t))return 1;
		}
	}
	vis[x]=0;return 0;
}
bool spfa(){
	for(int i=n+2;i>=1;i--)dis[i]=inf;
	dis[n+1]=0;memset(vis,0,sizeof(vis));
	return dfs_spfa(n+1);
}
bool check(db mid){
	for(int i=1;i<=eot;i++)e[i].w+=mid;
	bool ret=spfa();
	for(int i=1;i<=eot;i++)e[i].w-=mid;
	return ret;
}
int main(){
	n=read(),m=read();
	for(int i=1,a,b,c,d,e,f;i<=m;i++){
		e=read(),f=read(),a=read();
		b=read(),c=read(),d=read();
		add(e,f,b+d);if(c)add(f,e,a-d);
	}
	db l=0,r=inf,mid;
	while(r-l>=1e-6){
		mid=(l+r)/2;
		check(mid)?l=mid:r=mid;
	}
	printf("%.2lf\n", l);
	return 0;
}
