#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m;
struct Network_Flow{
	int R,st,ed,head[155],eot,ans[155][155];
	struct edge{
		int t,nxt,w;
	}e[6005];
	void add(int u,int v,int c){
		e[++eot]=(edge){v,head[u],c};head[u]=eot;
		e[++eot]=(edge){u,head[v],c};head[v]=eot;
	}
	int dis[155],q[155],hd,tl;
	bool bfs(){
		memset(dis,0,sizeof(dis));
		hd=0,tl=0,q[++tl]=st,dis[st]=1;
		for(int x,i;hd<tl;){
			for(x=q[++hd],i=head[x];i;i=e[i].nxt)
				if(e[i].w&&!dis[e[i].t]){
					dis[e[i].t]=dis[x]+1;
					if(e[i].t==ed)return 1;
					q[++tl]=e[i].t;
				}
		}
		return 0;
	}
	int dfs(int u,int v,int w){
		if(u==v||!w)return w;int ret=0;
		for(int i=head[u];i;i=e[i].nxt)
			if(e[i].w&&dis[e[i].t]==dis[u]+1){
				int f=dfs(e[i].t,v,min(e[i].w,w-ret));
				e[i].w-=f,e[i^1].w+=f,ret+=f;
				if(ret==w)break; 
			}
		if(!ret)dis[u]=0;
		return ret;
	}
	int dinic(){
		for(R=0;bfs();)R+=dfs(st,ed,0x3f3f3f3f);
		memset(from,0,sizeof(from));return R;
	}
	bool from[155];
	int Dfs(int x){
		from[x]=1;for(int i=head[x];i;i=e[i].nxt)
			if(e[i].w&&!from[e[i].t])Dfs(e[i].t);
	}
	int query(int x){
		int ret=0;for(int i=1;i<n;i++)
			for(int j=i+1;j<=n;j++)ret+=ans[i][j]<=x;
		return ret;
	}
}W;
int q1[155],q2[155];
void solve(int l,int r){
	if(l==r)return;W.st=q1[l],W.ed=q1[r];
	for(int i=2;i<W.eot;i+=2)
		W.e[i].w=W.e[i^1].w=(W.e[i].w+W.e[i^1].w)>>1;
	int flow=W.dinic();W.Dfs(W.st);
	for(int i=1;i<=n;i++)if(W.from[i])
		for(int j=1;j<=n;j++)if(!W.from[j])
			W.ans[i][j]=W.ans[j][i]=min(W.ans[i][j],flow);
	int L=l,R=r;for(int i=l;i<=r;i++)
		W.from[q1[i]]?q2[L++]=q1[i]:q2[R--]=q1[i];
	for(int i=l;i<=r;i++)q1[i]=q2[i];
	solve(l,L-1),solve(R+1,r);
}
int main() {
	for(int T=read();T--;putchar('\n')){
		n=read(),m=read(),W.eot=1;
		for(int i=1;i<=n;i++)W.head[i]=0,q1[i]=i;
		for(int i=1,u,v,w;i<=m;i++)
			u=read(),v=read(),w=read(),W.add(u,v,w);
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)W.ans[i][j]=0x3f3f3f3f;
		solve(1,n);
		for(int Q=read(),x;Q--;)
			x=read(),printf("%d\n", W.query(x));
	}
	return 0;
}
