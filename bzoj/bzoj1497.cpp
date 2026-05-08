#include<bits/stdc++.h>
#define _ 55005
#define __ 320000
#define inf 1000000000
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,st,ed,eot=1,head[_],ans;
struct edge{
	int t,nxt,w;
}e[__];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],0};head[v]=eot;
}
int d[_],q[_];
bool bfs(){
	memset(d,-1,sizeof(d));
	int hd=0,tl=1;q[hd]=st,d[st]=0;
	for(int x;hd!=tl;){
		x=q[hd++];if(hd==55005)hd=1;
		if(x==ed)return 1;
		for(int i=head[x];i;i=e[i].nxt){
			if(e[i].w>0&&d[e[i].t]==-1){
				d[e[i].t]=d[x]+1,q[tl]=e[i].t;
				tl++;if(tl==55005)tl=1;
			}
		}
	}
	return d[ed]!=-1;
}
int dfs(int u,int v,int w){
	if(u==v)return w;int ret=0;
	for(int i=head[u];i;i=e[i].nxt){
		if(e[i].w>0&&d[e[i].t]==d[u]+1){
			int flow=dfs(e[i].t,ed,min(w-ret,e[i].w));
			ret+=flow,e[i].w-=flow,e[i^1].w+=flow;
		}
	}
	if(!ret)d[u]=-2;return ret;
}
int dinic(){
	int ret=0;
	while(bfs())ret+=dfs(st,ed,inf);
//	cout<<ans<<" "<<ret<<endl;
	return ans-ret;
}
int main(){
	n=read(),m=read(),st=n+m+1,ed=st+1;
	for(int i=1,x;i<=n;i++)x=read(),add(st,i,x);
	for(int i=1,x,y,z;i<=m;i++){
		x=read(),y=read(),z=read();
		ans+=z,add(i+n,ed,z);
		add(x,i+n,inf),add(y,i+n,inf);
	}
	printf("%d\n", dinic());
	return 0;
}
/*
5 5
1 2 3 4 5
1 2 3
2 3 4
1 3 3
1 4 2
4 5 3
*/
