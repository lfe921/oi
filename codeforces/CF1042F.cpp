#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,k,root,head[1000005],eot,deg[1000005],ans;
struct edge{
	int t,nxt;
}e[2000005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot,deg[u]++;
	e[++eot]=(edge){u,head[v]};head[v]=eot,deg[v]++;
}
int dfs(int x,int pa){
	int leaf=1,mn=2000000,mx=0,cnt=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		int tmp=dfs(e[i].t,x)+1;leaf=0;
		if(tmp<=(k>>1))mx=max(mx,tmp);
		else mn=min(mn,tmp),cnt++;
	}
	if(leaf)return 0;
	if(mx==0){ans+=cnt-1;return mn;}
	if(mn==2000000){return mx;}
	if(mx+mn<=k){ans+=cnt-1;return mn;}
	ans+=cnt;return mx;
}
int main(){
	n=read(),k=read(),root=1;
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	while(deg[root]<2)root++;
	dfs(root,0);
	printf("%d\n", ans+1);
	return 0;
}
