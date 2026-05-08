/*
树边边权只能改小，非树边边权只能改大，不然不优. 
对于一个树边i和一个非树边j，若j覆盖i，则必有. 
wi-di<=wj+dj. 
di,dj为修改的边权权值. 
即wi-wj<=di+dj. 
由于wi-wj为定值，因此可以这样连边: 
add(s,树边,flow=1,cost=0). 
add(非树边,t,flow=1,cost=0). 
add(树边,非树边,flow=1,cost=wi-wj) (if(wi-wj>0)). 
跑最大费用可行流，应该可以证明流对应着一种原来的方案. 
*/
#include<cstdio>
#include<cstring>
const int N=800,M=200000;
int et=1,la[N],l,r,q[2000],in[N],p[N],dis[N],s,t,flow,cost;
struct E {
	int to,flow,cost,nxt;
} e[M<<1];
void add(int x,int y,int f,int c) {
	e[++et]=(E) {y,f,c,la[x]},la[x]=et;
	e[++et]=(E) {x,0,-c,la[y]},la[y]=et;
}
int bfs() {
	memset(dis,-63,sizeof(dis));
	for(q[l=r=1]=s,in[s]=1,dis[s]=0; l<=r; in[q[l++]]=0)
		for(int i=la[q[l]]; i; i=e[i].nxt)
			if(e[i].flow&&dis[e[i].to]<dis[q[l]]+e[i].cost)
				dis[e[i].to]=dis[q[l]]+e[i].cost,p[e[i].to]=i,
				             !in[e[i].to]?in[q[++r]=e[i].to]=1:1;
	return dis[t]>0;
}
int mincost() {
	while(bfs()) {
		for(int u=t; u!=s; u=e[p[u]^1].to)
			e[p[u]].flow--,e[p[u]^1].flow++;
		flow++,cost+=dis[t];
	}
	return cost;
}
int n,m,x,y,v,i,j,fa[N],dep[N],pre[N],_et=1,_la[N];
struct D {
	int x,y,v,f;
} d[N];
struct _E {
	int to,nxt;
} _e[N];
#define _add(x,y) (_e[++_et]=(_E){y,_la[x]},_la[x]=_et)
void dfs(int x) {
	for(int i=_la[x]; i; i=_e[i].nxt)
		if(!dep[_e[i].to])
			dep[_e[i].to]=dep[x]+1,fa[_e[i].to]=x,
			                                    pre[_e[i].to]=i>>1,dfs(_e[i].to);
}
int main() {
	scanf("%d%d",&n,&m);
	s=m+1,t=s+1;
	for(i=1; i<=m; i++) {
		scanf("%d%d%d",&x,&y,&v);
		if(x>y)j=x,x=y,y=j;
		d[i]=(D) {
			x,y,v,0
		};
	}
	for(i=1; i<n; d[j].f=1,i++) {
		scanf("%d%d",&x,&y);
		if(x>y)j=x,x=y,y=j;
		for(j=1; j<=m&&!(d[j].x==x&&d[j].y==y); j++);
	}
	for(i=1; i<=m; i++)
		if(d[i].f)_add(d[i].x,d[i].y),_add(d[i].y,d[i].x),add(s,i,1,0);
		else _et+=2,add(i,t,1,0);
	for(dfs(dep[1]=1),i=1; i<=m; i++)
		if(d[i].f==0) {
			if(dep[x=d[i].x]<dep[y=d[i].y])j=x,x=y,y=j;
			for(; dep[x]>dep[y]; x=fa[x])
				if(d[pre[x]].v>d[i].v)add(pre[x],i,1,d[pre[x]].v-d[i].v);
			if(x!=y)for(; x!=y; x=fa[x],y=fa[y]) {
					if(d[pre[x]].v>d[i].v)add(pre[x],i,1,d[pre[x]].v-d[i].v);
					if(d[pre[y]].v>d[i].v)add(pre[y],i,1,d[pre[y]].v-d[i].v);
				}
		}
	printf("%d",mincost());
}
