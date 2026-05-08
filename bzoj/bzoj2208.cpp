#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,eot,head[2005],eoe,heah[2005];
char ss[2005];
struct edge{
	int t,nxt;
}a[4000005],e[4000005];
void add(int u,int v){
	a[++eoe]=(edge){v,heah[u]};heah[u]=eoe;
}
int dfn[2005],low[2005],idx,stk[2005],top;
bool istk[2005];
int from[2005],tot,siz[2005];
void tarjan(int x){
	dfn[x]=low[x]=++idx;
	istk[x]=1,stk[++top]=x;
	for(int i=heah[x];i;i=a[i].nxt){
		if(!dfn[a[i].t]){
			tarjan(a[i].t);
			low[x]=min(low[x],low[a[i].t]);
		}
		else if(istk[a[i].t])
			low[x]=min(low[x],dfn[a[i].t]);
	}
	if(low[x]==dfn[x]){
		for(tot++;stk[top+1]!=x;){
			istk[stk[top]]=0;
			from[stk[top]]=tot;
			siz[tot]++,top--;
		}
	}
}
int deg[2005],mark[2005][100],ans;
void ins(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;deg[v]++;
}
int main(){
	n=read();
	for(int i=1;i<=n;i++){
		scanf("%s", ss+1);
		for(int j=1;j<=n;j++)if(ss[j]-'0')add(i,j);
	}
	for(int i=1;i<=n;i++)if(!dfn[i])tarjan(i);
	for(int i=1;i<=n;i++)for(int j=heah[i];j;j=a[j].nxt)
		if(from[i]!=from[a[j].t])ins(from[a[j].t],from[i]);
	top=0;int now;
	for(int i=1; i<=n; i++)
		mark[from[i]][i/30+1]|=(1<<(i%30));
	for(int i=1; i<=tot; i++)if(!deg[i])stk[++top]=i;
	while(top) {
		now=stk[top--];
		for(int i=head[now]; i; i=e[i].nxt) {
			for(int j=1; j<=n/30+1; j++)
				mark[e[i].t][j]|=mark[now][j];
			deg[e[i].t]--;
			if(!deg[e[i].t])stk[++top]=e[i].t;
		}
	}
	for(int i=1; i<=tot; i++)for(int j=1; j<=n; j++)
		if((mark[i][j/30+1])&(1<<(j%30)))ans+=siz[i];
	printf("%d", ans);
	return 0;
}
