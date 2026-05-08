#include<bits/stdc++.h>
#define _ 80005
#define __ 160005
#define ll long long
#define inf 1000000000
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int N,p,m,f,n,s,ans,eot=1,head[_],st,ed;
struct edge{
	int f,t,nxt;
	ll v,c;
}e[__];
void add(int u,int v,ll w,ll c){
	e[++eot]=(edge){u,v,head[u],w,c};	head[u]=eot;
	e[++eot]=(edge){v,u,head[v],0,-c};	head[v]=eot;
}
int d[_]/*,q[_]*/,from[_];bool vis[_];
queue<int> q;
bool spfa(){
	for(ll i=st;i<=ed;i++)d[i]=inf;
	memset(vis,0,sizeof(vis));
//	int hd=0,tl=1;q[hd]=st;
	d[st]=0,vis[st]=1;
	q.push(st);
	for(int x;!q.empty();){
		x=q.front();q.pop();vis[x]=0;
//	for(int x;hd!=tl;){
//		x=q[hd++];if(hd==2005)hd=1;vis[x]=0;
		for(int i=head[x];~i;i=e[i].nxt){
			if(e[i].v&&d[e[i].t]>d[x]+e[i].c){
				d[e[i].t]=d[x]+e[i].c;
				from[e[i].t]=i;
				if(!vis[e[i].t]){
					vis[e[i].t]=1;
					q.push(e[i].t);
				//	q[tl]=e[i].t;if((++tl)==2005)tl=1;
				}
			}
		}
	}
	return d[ed]!=inf;
}
ll mcf(){
	ll tmp=inf,ret=0;
	for(ll i=from[ed];i;i=from[e[i].f])tmp=min(tmp,e[i].v);
	for(ll i=from[ed];i;i=from[e[i].f])
		e[i].v-=tmp,e[i^1].v+=tmp;
	ret+=tmp*d[ed];
	return ret;
}
ll mcfx(){
	ll ret=0;while(spfa())ret+=mcf();return ret;
}
int main(){
	N=read(),st=0,ed=N*2+1;
	memset(head,-1,sizeof(head));
	for(int i=1,x;i<=N;i++)
		x=read(),add(st,i,x,0),add(i+N,ed,x,0);
	p=read(),m=read(),f=read(),n=read(),s=read();
	for(int i=1;i<=N;i++){
		if(i+1<=N)add(i,i+1,inf,0);
		if(i+m<=N)add(i,i+m+N,inf,f);
		if(i+n<=N)add(i,i+n+N,inf,s);
		add(st,i+N,inf,p);
	}
	printf("%lld\n", mcfx());
	return 0;
}
/*
3
1 7 5 
11 2 2 3 1
*/
