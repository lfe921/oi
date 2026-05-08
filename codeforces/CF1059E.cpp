#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,l,head[100005],fa[100005][20],eot;
ll s,sum[100005];
struct edge{
	int t,nxt;
}e[100005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
int w[100005],dep[100005],up[100005],to[100005];
int dfs(int x){
	int ret=0,chose=0;
	for(int i=head[x];i;i=e[i].nxt){
		ret+=dfs(e[i].t);
		if(to[e[i].t]!=e[i].t&&(!chose||dep[chose]>dep[to[e[i].t]]))
			chose=to[e[i].t];
	}
	chose?to[x]=chose:(ret++,to[x]=up[x]);
	return ret;
}
int main(){
	n=read(),l=read(),s=read();
	for(int i=1;i<=n;i++){
		sum[i]=w[i]=read();
		if(w[i]>s)return puts("-1"),0;
	}
	up[1]=1;
	for(int i=2;i<=n;i++){
		fa[i][0]=read(),add(fa[i][0],i);
		dep[i]=dep[fa[i][0]]+1;
		sum[i]+=sum[fa[i][0]],up[i]=i;
		for(int j=1;j<=17;j++)
			fa[i][j]=fa[fa[i][j-1]][j-1];
		for(int j=17,L=l-1;j>=0;j--)
			if(L>=(1<<j)&&fa[up[i]][j]){
				if(sum[i]-sum[fa[fa[up[i]][j]][0]]<=s)
					up[i]=fa[up[i]][j],L-=(1<<j);
			}
	}
	printf("%d\n", dfs(1));
	return 0;
}
