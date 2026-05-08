#include<bits/stdc++.h>
#define inf 2147483647
#define maxn 200005
#define ll long long
using namespace std;
int n,head[maxn],eot=1,s,t,ans,all;
ll prime[maxn],pcnt;
bool use[maxn];
void init(){
	for(int i=2;i<=n;i++){
		if(!use[i])prime[++pcnt]=i;
		for(int j=1;j<=pcnt&&(ll)prime[j]*(ll)i<=n;j++){
			use[i*prime[j]]=1;
			if(i%prime[j]==0)break;
		}
	}
}
struct edge{
	int f,t,nxt,c,w;
}e[maxn*10];
void add(int u,int v,int c,int val){
	e[++eot]=(edge){u,v,head[u],c,val};
	head[u]=eot;
	e[++eot]=(edge){v,u,head[v],0,-val};
	head[v]=eot;
}
int bei(int x,int mx){
	ll y=x;
	while(((ll)y*(ll)x)<=(ll)mx)y*=(ll)x;
	return y;
}
void build(){
	for(int i=1;i<=pcnt;i++){
		if(prime[i]>=n/2)ans+=prime[i];
		else if((ll)prime[i]*(ll)prime[i]<=n){
			add(s,i,1,0);
			ans+=bei(prime[i],n);
		}
		else {
			if(!all)all=i;
			add(i,t,1,0);
			ans+=prime[i];
		}
	}
	all--;
	for(int i=1;i<=all;i++){
		for(int j=all+1;j<=pcnt;j++){
			if((ll)prime[i]*(ll)prime[j]>n)break;
			int tmp=bei(prime[i],n/prime[j])*prime[j]-bei(prime[i],n)-prime[j];
			if(tmp>0)add(i,j,1,tmp);//tmp<0 --> 不如分开选.  
		}
	}
}
int dis[maxn];
bool vis[maxn];
int q[maxn],from[maxn];
bool spfa(){
	for(int i=s;i<=t;i++)dis[i]=-inf;
	memset(vis,0,sizeof(vis));
	q[1]=s,dis[s]=0,vis[s]=1;
	int l=0,r=1;
	while(l!=r){
		l++;if(l==200000)l=0;
		int x=q[l];
		for(int i=head[x];i;i=e[i].nxt){
			if(e[i].c&&dis[x]+e[i].w>dis[e[i].t]){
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
	return dis[t]>=0;
}
void mcf(){
	int tmp=inf;
	for(int i=from[t];i;i=from[e[i].f])tmp=min(tmp,e[i].c);
	for(int i=from[t];i;i=from[e[i].f])ans+=tmp*e[i].w,e[i].c-=tmp,e[i^1].c+=tmp;
}
void mcfx(){while(spfa())mcf();}
int main(){
	scanf("%d", &n);
	init();s=0,t=pcnt+1;
	build();mcfx();
	printf("%d\n",ans+1);
	return 0;
}
