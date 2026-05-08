#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot,ans;
struct edge{
	int t,nxt;
}e[300005],a[600005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
int dfn[100005],low[100005],idx;
int q[100005],top;
int belong[100005],siz[100005],block;
void tarjan(int x){
	dfn[x]=low[x]=++idx,q[++top]=x;
	for(int i=head[x];i;i=e[i].nxt){
		if(!dfn[e[i].t]){
			tarjan(e[i].t);
			low[x]=min(low[x],low[e[i].t]);
		}
		else if(!belong[e[i].t])
			low[x]=min(low[x],dfn[e[i].t]);
	}
	if(low[x]==dfn[x]){
		for(block++;top&&q[top+1]!=x;siz[block]++)belong[q[top--]]=block;
	}
}
int Head[100005],Eot,deg[100005];
void Add(int u,int v){
	a[++Eot]=(edge){v,Head[u]};Head[u]=Eot,deg[v]++;
}
bool vis[100005];
void build(){
	for(int i=1;i<=n;i++){
		for(int j=head[i];j;j=e[j].nxt){
			if(belong[i]!=belong[e[j].t]&&!vis[belong[e[j].t]])
				Add(belong[i],belong[e[j].t]),vis[belong[e[j].t]]=1;
		}
		for(int j=head[i];j;j=e[j].nxt){
			if(belong[i]!=belong[e[j].t])vis[belong[e[j].t]]=0;
		}
	}
}
bool check(int x){
	if(deg[x]!=0||siz[x]!=1)return 0;
	for(int i=Head[x];i;i=a[i].nxt)
		if(deg[a[i].t]==1)return 0;
	return 1;
}
int main(){
	n=read(),m=read();
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),add(u,v);
	for(int i=1;i<=n;i++)if(!dfn[i])tarjan(i);
	build();
	for(int i=1;i<=block;i++)if(!deg[i])ans++;
	for(int i=1;i<=block;i++)
		if(check(i)){ans--;break;}
	printf("%.6lf\n", (double)(n-ans)/n);
	return 0;
}
