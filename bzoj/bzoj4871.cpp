//https://blog.csdn.net/Starria/article/details/78933634
#include<bits/stdc++.h>
#define y e[i].t
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int T,x,n,head[500005],eot,deg[500005];
struct edge{
	int t,nxt;
}e[1000005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot,deg[v]++;
	e[++eot]=(edge){u,head[v]};head[v]=eot,deg[u]++;
}
inline void MAX(int &a,int b){a<b?a=b:0;return;}
int dp[500005][6],ans;
void dfs(int x,int pa){
	dp[x][0]=dp[x][2]=dp[x][3]=deg[x];
	dp[x][1]=1;int mx=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;dfs(e[i].t,x);
		MAX(ans,dp[x][0]+dp[y][3]-(x==1));//子树中有一个"三叉戟"  
		MAX(ans,dp[x][3]+dp[y][0]-(x==1));//子树中有一条链. 
		MAX(ans,dp[x][2]+dp[y][1]-(x==1));
		MAX(ans,dp[x][2]+dp[y][2]-(x==1));//-(x==1):1号结点上方没有父亲.  
		MAX(ans,dp[x][1]+dp[y][2]);
		MAX(ans,dp[x][1]+dp[y][1]-1); 
		MAX(dp[x][1],max(dp[y][1],dp[y][2]+1));
		MAX(dp[x][3],dp[x][0]+max(dp[y][1],dp[y][2])-1);//这里要用到dp[x][0] 
		MAX(dp[x][3],(dp[x][2]-1)+dp[y][0]);//这里要用到dp[x][2] 
		MAX(dp[x][3],dp[y][3]+deg[x]-1);
		MAX(dp[x][3],mx+dp[y][0]+((deg[x]-1)-1));
		//前一个 -1: 有一条链被选了. 后一个 -1: 子树中选了一个柺链.  
		MAX(dp[x][3],dp[y][3]+deg[x]-1);
		MAX(dp[x][2],(dp[x][0]-1)+dp[y][0]);
		MAX(dp[x][0],dp[y][0]+deg[x]-1);
		MAX(dp[x][2],dp[x][0]);
		MAX(dp[x][3],dp[x][2]);
		MAX(mx,dp[y][1]);MAX(mx,dp[y][2]);
	}
	deg[x]=0;
}
int main(){
//  freopen("test.in","r",stdin);
	T=read(),x=(read()<<1);
	for(;T--;T?memset(head,0,sizeof(head)):0){
		eot=ans=0,n=read();
		for(int i=1;i<=x;i++)read();
		for(int i=2,u,v;i<=n;i++)
			u=read(),v=read(),add(u,v),deg[i]--;
		dfs(1,0);printf("%d\n", ans);
	}
	return 0;
}
