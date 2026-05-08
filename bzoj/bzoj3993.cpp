#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
#define inf 1000000000
#define db double
struct Network_Flow{
	int st,ed,head[155],eot;db R;
	Network_Flow() {eot=1;}
	struct edge{
		int t,nxt;db w;
	}e[6005];
	void add(int u,int v,db c){
		e[++eot]=(edge){v,head[u],c};head[u]=eot;
		e[++eot]=(edge){u,head[v],0};head[v]=eot;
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
	db dfs(int u,int v,db w){
		if(u==v||!w)return w;db ret=0;
		for(int i=head[u];i;i=e[i].nxt)
			if(e[i].w&&dis[e[i].t]==dis[u]+1){
				db f=dfs(e[i].t,v,min(e[i].w,w-ret));
				e[i].w-=f,e[i^1].w+=f,ret+=f;
				if(ret==w)break; 
			}
		if(!ret)dis[u]=0;
		return ret;
	}
	db dinic(){for(R=0;bfs();)R+=dfs(st,ed,inf);return R;}
}W;
int n,m,a[55];db b[55],sum;
bool check(db mid){
	for(int i=2;i<W.eot;i+=2)
		W.e[i].w+=W.e[i^1].w,W.e[i^1].w=0;
	for(int i=W.head[W.ed];i;i=W.e[i].nxt)
		W.e[i^1].w=b[W.e[i].t-n]*mid;
	return fabs(W.dinic()-sum)<1e-6;
}
int main() {
	n=read(),m=read(),W.st=0,W.ed=n+m+1;
	for(int i=1;i<=n;i++)a[i]=read(),W.add(W.st,i,a[i]),sum+=a[i];
	for(int i=1;i<=m;i++)b[i]=read(),W.add(n+i,W.ed,inf);
	for(int i=1;i<=m;i++)for(int j=1;j<=n;j++)
		if(read())W.add(j,n+i,inf);db l=0,r=inf,ans,mid;
	for(mid=(l+r)/2.00;r-l>1e-6;mid=(l+r)/2.00)
		check(mid)?ans=mid,r=mid:l=mid;
	printf("%lf\n", ans);
	return 0;
}
