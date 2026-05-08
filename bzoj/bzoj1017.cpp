/*
f[i][j][k]表示第i个物品，有j件用于上层的合成，花费金钱是k所能获得的最大力量. 
g[i][j]表示x的前i个儿子的子树，花费j的钱，所能获得的最大力量. 
*/
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,val[55],cost[55],lim[55];
int eot,head[55],fa[55],ninja_jay;
struct edge{
	int t,nxt,lim;
}e[20005];
void add(int u,int v,int limit){
	e[++eot]=(edge){v,head[u],limit};
	head[u]=eot,fa[v]=u;
}
int f[55][105][2005],g[55][2005],ans[55][2005],all;
void dfs(int x){
	if(!head[x]){//基础装备.  
		for(int i=0;i<=lim[x];i++)
			for(int j=i;j<=lim[x];j++)
				f[x][i][j*cost[x]]=(j-i)*val[x];
		return;
	}
	lim[x]=2147483647;
	for(int i=head[x];i;i=e[i].nxt){
		dfs(e[i].t),cost[x]+=cost[e[i].t]*e[i].lim;
		lim[x]=min(lim[x],lim[e[i].t]/e[i].lim);
	}
	lim[x]=min(lim[x],m/cost[x]);
	memset(g,-0x3f3f3f3f,sizeof(g));
	g[0][0]=0;int sz=1;
	for(int limit=lim[x];~limit;limit--,sz=1){
		for(int i=head[x];i;i=e[i].nxt,sz++){
			for(int p=0;p<=m;p++)for(int q=0;q<=p;q++)
				g[sz][p]=max(g[sz][p],g[sz-1][p-q]+f[e[i].t][limit*e[i].lim][q]);
		}
		for(int i=0;i<=limit;i++)for(int j=0;j<=m;j++)
			f[x][i][j]=max(f[x][i][j],g[sz-1][j]+(limit-i)*val[x]);
	}
}
int main(){
//	freopen("ninja.in","r",stdin);
	n=read(),m=read();int Owen,vani,lla;
	memset(f,-0x3f3f3f3f,sizeof(f));
	for(int i=1;i<=n;i++){
		val[i]=read();
		if(getchar()=='A'){
			Owen=read();
			for(int j=1;j<=Owen;j++){
				vani=read(),lla=read();
				add(i,vani,lla);
			}
		}
		else cost[i]=read(),lim[i]=min(read(),m/cost[i]);
	}
	for(int i=1;i<=n;i++)if(!fa[i]){
		dfs(i);all++;
		for(int j=0;j<=m;j++)
			for(int p=0;p<=j;p++)
				for(int q=0;q<=lim[i];q++)
					ans[all][j]=max(ans[all][j],ans[all-1][p]+f[i][q][j-p]);
	}
	for(int i=0;i<=m;i++)ninja_jay=max(ninja_jay,ans[all][i]);
	printf("%d\n", ninja_jay);
	return 0;
}
