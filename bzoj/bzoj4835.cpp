#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot;
struct edge{
	int t,nxt;
}e[100005];
bool in[100005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot,in[v]=1;
}
int siz[100005];
ll f[100005];
ll calc(int x,int pa){
	int ret=x>pa;
	for(int i=head[x];i;i=e[i].nxt)
		ret+=calc(e[i].t,pa);
	return ret;
}
void dfs(int x){
	siz[x]=1,f[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		dfs(e[i].t);siz[x]+=siz[e[i].t];
	}
	int hf=siz[x]&1?0:siz[x]>>1;
	for(int i=head[x];i;i=e[i].nxt){
		if(siz[e[i].t]==hf)f[x]=f[x]*f[e[i].t]%mod*calc(e[i].t,x)%mod;
		else f[x]=f[x]*f[e[i].t]%mod*siz[e[i].t]%mod;
	}
}
int main(){
	for(int T=read();T--;){
		n=read(),m=read(),eot=0;
		memset(head,0,sizeof(head));
		for(int i=1;i<=n;i++)in[i]=0;
		for(int i=1,u,v;i<=m;i++)
			u=read(),v=read(),add(u,v);
		for(int i=1;i<=n;i++)if(!in[i])
			{dfs(i);printf("%lld\n", f[i]);break;}
	}
	return 0;
}
