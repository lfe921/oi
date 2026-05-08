#include<iostream>
#include<cstdio>
#include<cstring>
#define inf 0x7fffffff
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,cnt=1,ans1,ans2,dis[501],from[501],head[501],q[501],S,T;
bool inq[501];
struct edge {
	int from,to,next,v,c;
} e[100001];
void ins(int u,int v,int w,int c) {
	e[++cnt]=(edge){u,v,head[u],w,c};
	head[u]=cnt;
}
void add(int u,int v,int w,int c) {
	ins(u,v,w,c);ins(v,u,0,-c);
}
bool spfa() {
	int t=0,w=1,i,now;
	for(int i=S; i<=T; i++)dis[i]=inf;
	q[0]=S,dis[S]=0,inq[S]=1;
	while(t!=w) {
		now=q[t];
		t++;
		if(t==500)t=0;
		i=head[now];
		while(i) {
			if(e[i].v&&e[i].c+dis[now]<dis[e[i].to]) {
				dis[e[i].to]=dis[now]+e[i].c;
				from[e[i].to]=i;
				if(!inq[e[i].to]) {
					inq[e[i].to]=1;
					q[w++]=e[i].to;
					if(w==500)w=0;
				}
			}
			i=e[i].next;
		}
		inq[now]=0;
	}
	if(dis[T]==inf)return 0;
	return 1;
}
void mcf() {
	int x=inf,i;
	i=from[T];
	while(i) {
		x=min(x,e[i].v);
		i=from[e[i].from];
	}
	ans1++;
	i=from[T];
	while(i) {
		ans2+=x*e[i].c;
		e[i].v-=x;
		e[i^1].v+=x;
		i=from[e[i].from];
	}
}
int main() {
	n=read(),m=read(),S=1,T=2*n;
	for(int i=1; i<=m; i++) {
		int u=read(),v=read(),w=read();
		add(u+n,v,1,w);
	}
	for(int i=2; i<n; i++)add(i,i+n,1,0);
	add(1,S+n,inf,0);
	add(n,T,inf,0);
	while(spfa())mcf();
	printf("%d %d",ans1,ans2);
	return 0;
}
