#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline ll min(const ll &x,const ll &y) {return x<y?x:y;}
inline ll max(const ll &x,const ll &y) {return x>y?x:y;}
inline int updmn(ll &x,const ll &y){return x<y?1:x=y,0;}
inline int updmx(ll &x,const ll &y){return x>y?1:x=y,0;}
int head[2005],eot;
struct edge{
	int t,nxt;ll w;
}e[4005];
#define to e[i].t
void add(int u,int v,ll w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot; 
}
ll n,k,siz[2005],dp[2005][2005],tmp[2005];
void dfs(int x,int pa){
	siz[x]=1;int up;ll Tmp;
	for(int i=head[x];i;i=e[i].nxt){
		if(to==pa)continue;
		dfs(to,x),up=min(k,siz[x]+siz[to]);
		for(int j=0;j<=up;j++)tmp[j]=0;
		for(ll p=0;p<=siz[x];p++)for(ll q=0;q<=siz[to];q++){
			Tmp=q*(k-q)+(siz[to]-q)*(n-siz[to]-(k-q));
			tmp[p+q]=max(tmp[p+q],dp[x][p]+dp[to][q]+Tmp*e[i].w);
		}
		siz[x]+=siz[e[i].t];
		for(int j=0;j<=up;j++)dp[x][j]=tmp[j];
	}
}
int main(){
	n=read(),k=read();
	for(int i=1,u,v,w;i<n;i++)
		u=read(),v=read(),w=read(),add(u,v,w);
	dfs(1,0);
	printf("%lld\n", dp[1][k]);
	return 0;
}
