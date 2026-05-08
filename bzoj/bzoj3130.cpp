/*
二分，最大流. 
如果已知一个最大流网络，Bob就可以将p的费用全部放在最大边上使得总费用最大，因此Alice就要选一个最大边最小的最大流. 
先求出最大流maxflow，然后二分最大边，如果依然可以跑出maxflow的最大流量说明可行. 
*/
#include<bits/stdc++.h>
#define ll long long
#define _ 105
#define __ 1005
#define ___ 2005
#define inf 1000000000
#define eps 1e-10
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,p,s,t,eot,head[_],dis[_],q[_];
double ans,mxf;
struct edge_type{int next,to;double v;}e[___];
struct data{int x,y;double v;}a[__];
void add_edge(int x,int y,double z){
	e[++eot]=(edge_type){head[x],y,z};head[x]=eot;
	e[++eot]=(edge_type){head[y],x,0};head[y]=eot;
}
bool bfs(){
	memset(dis,-1,sizeof(dis));
	int hd=0,tl=1;q[hd]=s,dis[s]=0;
	while(hd!=tl){
		int x=q[hd++];if(hd==_)hd=0;
		if(x==t)return 1;
		for(int i=head[x];i;i=e[i].next){
			if (e[i].v>eps&&dis[e[i].to]==-1){
				dis[e[i].to]=dis[x]+1;
				q[tl++]=e[i].to;if(tl==_)tl=0;
			}
		}
	}
	return 0;
}
double dfs(int x,double f){
	if(x==t)return f;
	double sum=0,tmp;
	for(int i=head[x];i;i=e[i].next){
		if (e[i].v>eps&&dis[e[i].to]==dis[x]+1){
			tmp=dfs(e[i].to,min(e[i].v,f-sum));
			e[i].v-=tmp;e[i^1].v+=tmp;sum+=tmp;
			if (fabs(f-sum)<=eps) return f;
		}
	}
	if(sum<eps)dis[x]=-1;
	return sum;
}
inline void dinic(){ans=0;while(bfs())ans+=dfs(s,inf);}
int main(){
	n=read(),m=read(),p=read(),s=1,t=n,eot=1;
	for(int i=1;i<=m;i++)a[i].x=read(),a[i].y=read(),a[i].v=read();
	for(int i=1;i<=m;i++)add_edge(a[i].x,a[i].y,a[i].v);
	dinic();mxf=ans;double l=0,r=0,mid;
	for(int i=1;i<=m;i++)r=max(r,a[i].v);
	while (fabs(l-r)>1e-6){
		mid=(l+r)/2;
		memset(head,0,sizeof(head));eot=1;
		for(int i=1;i<=m;i++)add_edge(a[i].x,a[i].y,min(a[i].v,mid));
		dinic();
		if (fabs(ans-mxf)<eps) r=mid;else l=mid;
	}
	printf("%.0lf\n%.5lf\n",mxf,l*(double)p);
	return 0;
}
