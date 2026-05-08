#include<bits/stdc++.h>
#define inf 2147483647
#define maxn 200005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,head[maxn],eot=1,s,t,ans;
struct edge{int f,t,nxt,c,w;}e[maxn*10];
void add(int u,int v,int c,int val){
	e[++eot]=(edge){u,v,head[u],c,val}; head[u]=eot;
	e[++eot]=(edge){v,u,head[v],0,-val};head[v]=eot;
}
int dis[maxn],from[maxn];
bool vis[maxn];
queue<int> q;
bool spfa(){
	memset(vis,0,sizeof(vis));
	for(int i=s;i<=t;i++)dis[i]=inf;
	q.push(s);dis[s]=0,vis[s]=1;
	while(!q.empty()){
		int x=q.front();q.pop();vis[x]=0;
		for(int i=head[x];i;i=e[i].nxt){
			if(e[i].c&&dis[x]+e[i].w<dis[e[i].t]){
				dis[e[i].t]=dis[x]+e[i].w;
			//	cout<<"    "<<e[i].t<<" "<<dis[e[i].t]<<endl;
				from[e[i].t]=i;
				if(!vis[e[i].t]){
					q.push(e[i].t);vis[e[i].t]=1;
				}
			}
		}
	}
//	cout<<"spfa_"<<dis[t]<<endl;
	return dis[t]!=inf;
}
void mcf(){
	int tmp=inf;
	for(int i=from[t];i;i=from[e[i].f])tmp=min(tmp,e[i].c);
	for(int i=from[t];i;i=from[e[i].f])ans+=tmp*e[i].w,e[i].c-=tmp,e[i^1].c+=tmp;
//	cout<<dis[t]<<" "<<tmp<<endl;
}
void mcfx(){ans=0;while(spfa())mcf();}
int main(){
	n=read();
	s=0,t=n+1;
	for(int i=1;i<=n;i++){
		int m=read();
		if(i!=1)add(i,1,inf,0);//回到起点.  
		add(i,t,m,0);
		for(int j=1;j<=m;j++){
			int b=read(),T=read();
			add(s,b,1,T);
			add(i,b,inf,T);
		}
	}
	mcfx();
	printf("%d\n",ans);
	return 0;
}
/*
6
2 2 1 3 2
2 4 3 5 4
2 5 5 6 6
0
0
0
*/
