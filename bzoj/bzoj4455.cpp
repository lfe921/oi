#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
    int x=0,fu=0;char ch=getchar();
    for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
    for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
    return fu?-x:x;
}
int n,m,head[20],eot,nn,a[20],top;
bool ed[20][20];
struct edge{
	int t,nxt;
}e[400];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
ll ans,f[20][20];
void dfs(int x,int pa){
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=pa)dfs(e[i].t,x);
	}
	for(int col=1;col<=top;col++){
		f[x][col]=1;ll tmp;
		for(int i=head[x];i;i=e[i].nxt){
			if(e[i].t==pa)continue;tmp=0;
			for(int Col=1;Col<=top;Col++){
				if(ed[a[col]][a[Col]])tmp+=f[e[i].t][Col];
			}
			f[x][col]*=tmp;
		}
	}
}
int main(){
	n=read(),m=read(),nn=1<<n;
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),ed[u][v]=ed[v][u]=1;
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	for(int s=0;s<nn;s++){
		top=0;ll tmp=0;
		for(int i=1;i<=n;i++)
			if(s&(1<<(i-1)))a[++top]=i;
		dfs(1,0);
		for(int i=1;i<=top;i++)tmp+=f[1][i];
		ans+=((n-top)&1)?-tmp:tmp;
	}
	printf("%lld\n", ans);
	return 0;
}
