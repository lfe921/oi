#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,dep[100005],head[100005],eot=1;
struct edge{
	int t,nxt;
}e[400005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[100005],sum[100005][2],Sum[2],ans;//1Å¼»·,0Ææ»·. 
void dfs(int x,int pa){
	dep[x]=dep[pa]+1;//cout<<"dfs_"<<pa<<" "<<x<<": "<<endl;
	for(int i=head[x];i;i=e[i].nxt)if(i!=fa[x]){
		if(!dep[e[i].t]){
			fa[e[i].t]=i^1,dfs(e[i].t,x);
			sum[x][0]+=sum[e[i].t][0];
			sum[x][1]+=sum[e[i].t][1];
		}
		else {
			if(dep[e[i].t]>dep[x])continue;
			if((dep[x]-dep[e[i].t])&1)
				sum[x][1]++,sum[e[i].t][1]--,Sum[1]++;
			else
				sum[x][0]++,sum[e[i].t][0]--,Sum[0]++;
		}
	}
//	cout<<"Finish_"<<pa<<"_"<<x<<endl;
//	cout<<"	";for(int i=1;i<=n;i++)cout<<sum[i][0]<<" ";cout<<endl;
//	cout<<"	";for(int i=1;i<=n;i++)cout<<sum[i][1]<<" ";cout<<endl;
}
int main(){
//	freopen("data.in","r",stdin);
	n=read(),m=read();
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),add(u,v);
	for(int i=1;i<=n;i++)
		if(!dep[i])dfs(i,0);
	for(int i=1;i<=n;i++)
		if(sum[i][0]==Sum[0]&&!sum[i][1]&&fa[i])ans++;
	if(Sum[0]==1)ans++;
	printf("%d\n", ans);
	return 0;
}
