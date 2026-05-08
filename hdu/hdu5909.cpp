#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,eot,head[1005],v[1005];
struct edge{
	int t,nxt;
}e[2005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int mx[1005],siz[1005],sum,root;
bool vis[1005];
void getroot(int x,int pa){
	siz[x]=1,mx[x]=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa||vis[e[i].t])continue;
		getroot(e[i].t,x);
		siz[x]+=siz[e[i].t];
		mx[x]=max(mx[x],siz[e[i].t]);
	}
	mx[x]=max(mx[x],sum-siz[x]);
	if(mx[x]<mx[root])root=x;
}
ll f[1005][1050],ans[1050];
void modify(int x,int pa){
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa||vis[e[i].t])continue;
		for(int j=0;j<m;j++)f[e[i].t][j]=0;
		for(int j=0;j<m;j++)(f[e[i].t][j^v[e[i].t]]+=f[x][j])%=mod;
		modify(e[i].t,x);
		for(int j=0;j<m;j++)(f[x][j]+=f[e[i].t][j])%=mod;
	}
}
void dfz(int x,int pa){
	for(int i=0;i<m;i++)f[x][i]=0;
	vis[x]=1,f[x][v[x]]=1;
	modify(x,pa);
	for(int i=0;i<m;i++)(ans[i]+=f[x][i])%=mod;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa||vis[e[i].t])continue;
		root=0,sum=siz[e[i].t];
		getroot(e[i].t,0);
		dfz(root,0);
	}
}
int main(){
//	freopen("test.in","r",stdin);
	for(int T=read();T--;){
		n=read(),m=read(),eot=0;
		memset(head,0,sizeof(head));
		for(int i=1;i<=n;i++)v[i]=read();
		for(int i=1,u,v;i<n;i++){
			u=read(),v=read(),add(u,v);
		}
		memset(vis,0,sizeof(vis));
		memset(ans,0,sizeof(ans));
		mx[root=0]=n,sum=n;
		getroot(1,0);
		dfz(root,0);
		for(int i=0;i<m-1;i++)printf("%lld ", ans[i]);
		printf("%lld\n", ans[m-1]);
	}
	return 0;
}
