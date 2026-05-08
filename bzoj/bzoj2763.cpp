#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,eot,head[10005];
struct edge{
	int t,nxt,w;
}e[100005];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
struct node{
	int po,dis,_k;
	node(int a=0,int b=0,int c=0):po(a),dis(b),_k(c) {}
	bool operator < (const node &B) const {return dis>B.dis;}
};
int st,ed,d[10005][15];bool vis[10005][15];
int DJ(){
	priority_queue<node> q;
	memset(d,0x3f,sizeof(d));
	d[st][0]=0;
	q.push(node(st,0,0));
	while(!q.empty()){
		node x=q.top();q.pop();
		if(vis[x.po][x._k])continue;
		vis[x.po][x._k]=1;
		if(x.po==ed){return x.dis;}
		for(int i=head[x.po];i;i=e[i].nxt){
			if(x._k<k &&x.dis<d[e[i].t][x._k+1]&&!vis[e[i].t][x._k+1])
				{d[e[i].t][x._k+1]=x.dis;q.push(node(e[i].t,x.dis,x._k+1));}
			if(!vis[e[i].t][x._k]&&d[e[i].t][x._k]>x.dis+e[i].w)
				{d[e[i].t][x._k]=x.dis+e[i].w;q.push(node(e[i].t,x.dis+e[i].w,x._k));}
		}
	}
}
int main(){
	n=read(),m=read(),k=read(),st=read(),ed=read();
	for(int i=1,u,v,w;i<=m;i++)
		u=read(),v=read(),w=read(),add(u,v,w);
	printf("%d\n", DJ());return 0;
}
/*
5 6 1
0 4
0 1 5
1 2 5
2 3 5
3 4 5
2 3 3
0 2 100
*/
