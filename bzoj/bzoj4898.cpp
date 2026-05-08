//https://www.cnblogs.com/GXZlegend/p/7570573.html
#include<bits/stdc++.h>
#define _ 105
#define __ 1005
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,K,b[_][__],s[_][__],val[_][_],cost[_][_];
int l=1,r,mid,ans,q[__],hd,tl,num[_];
ll dis[_];bool vis[_];
bool check(int mid){
	hd=1,tl=1;int x;
	for(int i=1;i<=n;i++)
		dis[i]=num[i]=vis[i]=0,q[tl++]=i;
	while(hd!=tl){
		x=q[hd++],vis[x]=0;if(hd==__)hd=1;
		for(int i=1;i<=n;i++){
			if(dis[i]<=dis[x]+val[x][i]-(ll)mid*cost[x][i]){
				dis[i]=dis[x]+val[x][i]-(ll)mid*cost[x][i];
				if(!vis[i]){
					if(num[i]==n)return 1;
					num[i]++,vis[i]=1;
					q[tl++]=i;if(tl==__)tl=1;
				}
			}
		}
	}
	return 0;
}
int main(){
	n=read(),m=read(),K=read();
	for(int i=1;i<=n;i++)
		for(int j=1;j<=K;j++)b[i][j]=read(),s[i][j]=read();
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
		for(int p=1;p<=K;p++)if(b[i][p]!=-1&&s[j][p]!=-1)
			val[i][j]=max(val[i][j],s[j][p]-b[i][p]);
	memset(cost,0x3f,sizeof(cost));
	for(int i=1,u,v,w;i<=m;i++)
		u=read(),v=read(),w=read(),cost[u][v]=w,r=max(r,w);
	for(int p=1;p<=n;p++)for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)cost[i][j]=min(cost[i][j],cost[i][p]+cost[p][j]);
	for(;l<=r;mid=(l+r)>>1){
		if(check(mid))ans=mid,l=mid+1;else r=mid-1;
	}
	printf("%d\n", ans);
	return 0;
}
