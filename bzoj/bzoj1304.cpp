//https://www.cnblogs.com/neighthorn/p/6188302.html
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[10005],eot,col[10005];
struct edge{
	int t,nxt;
}e[20005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int f[10005][2];
void dfs(int x,int pa){
	f[x][0]=f[x][1]=1;
	if(x<=m){
		if(col[x])f[x][0]=2147483647;
		else f[x][1]=2147483647;
	}
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		dfs(e[i].t,x);
		f[x][0]+=min(f[e[i].t][0]-1,f[e[i].t][1]);
		f[x][1]+=min(f[e[i].t][1]-1,f[e[i].t][0]);
	}
}
int main() {
	n=read(),m=read();
	for(int i=1;i<=m;i++)col[i]=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(m+1,0);
	printf("%d\n", min(f[m+1][0],f[m+1][1]));
	return 0;
}
