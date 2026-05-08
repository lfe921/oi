#include<bits/stdc++.h>
#include<queue>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,k,head[10005],eot,dist[10005],head2[10005],eot2;
bool vis[10005];
struct edge{
	int t,nxt,dis;
}e[10005],e2[10005];
void add2(int u,int v,int w){
	e2[++eot2]=(edge){v,head2[u],w};
	head2[u]=eot2;
}
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};
	head[u]=eot;
}
struct node{
	int f,id;
	bool operator < (const node &tmp) const {return f>tmp.f;}
};
priority_queue<node> q;
void dij(){
	for(int i=1;i<=n;i++)dist[i]=2147483647;
	q.push((node){0,1});
	dist[1]=0;
	while(!q.empty()){
		node x=q.top();q.pop();
		if(vis[x.id])continue;
		vis[x.id]=1;
		for(int i=head2[x.id];i;i=e2[i].nxt){
			if(dist[e2[i].t]>dist[x.id]+e2[i].dis){
				dist[e2[i].t]=dist[x.id]+e2[i].dis;
				q.push((node){dist[e2[i].t],e2[i].t}); 
			}
		}
	}
}
int ans[10005],ci[10005];
void a_star(){
	if(dist[n]==2147483647)return;
	q.push((node){dist[n],n});
	while(!q.empty()){
		node x=q.top();q.pop();
		ci[x.id]++;
		if(x.id==1)ans[ci[x.id]]=x.f;
		if(ci[x.id]<=k){
			for(int i=head[x.id];i;i=e[i].nxt){
				q.push((node){x.f+dist[e[i].t]-dist[x.id]+e[i].dis,e[i].t});
			}
		}
	}
}
int main(){
	int u,v,w;
	n=read(),m=read(),k=read();
	for(int i=1;i<=m;i++){
		u=read(),v=read(),w=read();
		add2(v,u,w),add(u,v,w);
	}
	dij();
	a_star();
	for(int i=1;i<=k;i++){
		if(ans[i])printf("%d\n", ans[i]);
		else puts("-1");
	}
}
/*
5 8 7
5 4 1
5 3 1
5 2 1
5 1 1
4 3 4
3 1 1
3 2 1
2 1 1
*/
