#include<bits/stdc++.h>
#define inf 2147483647
#define maxn 200005
#define ll long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,k,head[maxn],eot=1,s,t,ans,all;
struct edge{
	int f,t,nxt,c,w;
}e[maxn*10];
void add(int u,int v,int c,int val){
	e[++eot]=(edge){u,v,head[u],c,val};
	head[u]=eot;
	e[++eot]=(edge){v,u,head[v],0,-val};
	head[v]=eot;
}
int dis[maxn];
bool vis[maxn];
int q[maxn],from[maxn];
bool spfa(){
	for(int i=s;i<=t;i++)dis[i]=inf;
	memset(vis,0,sizeof(vis));
	q[1]=s,dis[s]=0,vis[s]=1;
	int l=0,r=1;
	while(l!=r){
		l++;if(l==200000)l=0;
		int x=q[l];
		for(int i=head[x];i;i=e[i].nxt){
			if(e[i].c&&dis[x]+e[i].w<dis[e[i].t]){
				dis[e[i].t]=dis[x]+e[i].w;
				from[e[i].t]=i;
				if(!vis[e[i].t]){
					r++;if(r==200000)r=0;
					q[r]=e[i].t,vis[e[i].t]=1;
				}
			}
		}
		vis[x]=0;
	}
	return dis[t]!=inf;
}
void mcf(){
	int tmp=inf;
	for(int i=from[t];i;i=from[e[i].f])tmp=min(tmp,e[i].c);
	for(int i=from[t];i;i=from[e[i].f])ans+=tmp*e[i].w,e[i].c-=tmp,e[i^1].c+=tmp;
}
void mcfx(){while(spfa())mcf();}
int a[maxn];
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read();
	s=0,t=n*2+1;
	for(int i=1;i<=n;i++){
		add(s,i,1,0);
		add(i+n,t,1,0);
		add(s,i+n,1,a[i]);
	}
	for(int i=1;i<=m;i++){
		int u=read(),v=read(),w=read();
		if(u>v)swap(u,v);add(u,v+n,1,w);
	}
	mcfx();
	printf("%d\n",ans);
	return 0;
}
/*
3 3 
1 100 100 
2 1 10 
1 3 1 
2 3 1 
*/
