#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,Head[100005],Eot,head[400005],eot;
struct edge{
	int t,nxt,w;
}E[400005],e[1200005];
void Add(int u,int v,int w){
	E[++Eot]=(edge){v,Head[u],w};Head[u]=Eot;
	E[++Eot]=(edge){u,Head[v],w};Head[v]=Eot;
}
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
}
pair<int,int> _q[100005];
#define MP make_pair
#define id(x) _q[x].second
#define pii pair<long long,int> 
priority_queue<pii,vector<pii>,greater<pii> > q;
long long dis[400005];
void DIJ(){
	memset(dis,0x3f,sizeof(dis));
	dis[0]=0,q.push(MP(0,0));
	for(pii now;!q.empty();){
		now=q.top(),q.pop();
		if(now.first!=dis[now.second])continue;
		for(int x=now.second,i=head[x];i;i=e[i].nxt){
			if(dis[e[i].t]>dis[x]+e[i].w){
				dis[e[i].t]=dis[x]+e[i].w;
				q.push(MP(dis[e[i].t],e[i].t));
			}
		}
	}
}
int main() {
	n=read(),m=read(),Eot=1;
	for(int i=1,u,v,w;i<=m;i++)
		u=read(),v=read(),w=read(),Add(u,v,w);
	for(int x=2,top=0,i;x<n;x++,top=0){
		for(i=Head[x];i;i=E[i].nxt)_q[++top]=MP(E[i].w,i);
		for(sort(_q+1,_q+1+top),i=1;i<=top;i++){
			i^1?add(id(i),id(i-1),0):(void)0;
			i^top?add(id(i),id(i+1),E[id(i+1)].w-E[id(i)].w):(void)0;
			add(id(i)^1,id(i),E[id(i)].w);
		}
	}
	for(int i=Head[1];i;i=E[i].nxt)add(0,i,E[i].w);
	for(int i=Head[n];i;i=E[i].nxt)add(i^1,1,E[i].w);
	DIJ(),printf("%lld\n", dis[1]);
	return 0;
}
