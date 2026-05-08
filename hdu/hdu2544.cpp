#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<cmath>
#include<algorithm>
#define maxn 500010
#define inf 2147483647
using namespace std;
struct edge {
	int to,dis,next;
} e[maxn];
int dl[maxn];//duilie
int vis[maxn];//走过没有
int edgenum,head[maxn];
void addedge(int f,int t,int dis) {
	e[++edgenum].next=head[f];
	e[edgenum].to=t;
	e[edgenum].dis=dis;
	head[f]=edgenum;
}
void add(int f,int t,int d){
	addedge(f,t,d);addedge(t,f,d);
}
long long minn[maxn];
void spfa() {
	int h=0,t=1;//head tail
	dl[1]=1;
	vis[1]=1;
	while(h<t) {
		h++;
		int huaji=dl[h];
		vis[huaji]=0;
		for(int i=head[huaji]; i; i=e[i].next) {
			if(minn[e[i].to]>(minn[huaji]+e[i].dis)) {
				minn[e[i].to]=minn[huaji]+e[i].dis;
				if(vis[e[i].to]==0) {
					vis[e[i].to]=1;
					t++;
					dl[t]=e[i].to;
				}
			}
		}
	}
}
int n,m;
int main() {
	while(scanf("%d%d", &n, &m)!=EOF&&n!=0&&m!=0) {
		memset(vis,0,sizeof(vis));
		memset(dl,0,sizeof(dl));
		memset(head,0,sizeof(head));
		for(int i=1; i<=n; i++)
			minn[i]=inf;
		minn[1]=0;
		for(int i=1; i<=m; i++) {
			int x,y,z;
			scanf("%d%d%d", &x, &y, &z);
			add(x,y,z);
		}
		spfa();
		printf("%d\n", minn[n]);
	}
	return 0;
}
