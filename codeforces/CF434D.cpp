#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline int min(const int &x,const int &y){return x<y?x:y;}
inline int max(const int &x,const int &y){return x>y?x:y;}
struct Network_Flow{
	int st,ed,head[10005],eot;
	Network_Flow() {eot=1;}
	struct edge{
		int t,nxt,f;
	}e[100005];
	void Add(int u,int v,int f){
		e[++eot]=(edge){v,head[u],f};head[u]=eot;
		e[++eot]=(edge){u,head[v],0};head[v]=eot;
	}
	int q[10005],d[10005];
	bool bfs(){
		memset(d,0,sizeof(d));
		int hd=0,tl=0;q[++tl]=st,d[st]=1;
		for(int x;hd<tl;){
			x=q[++hd];
			for(int i=head[x];i;i=e[i].nxt)
				if(d[e[i].t]==0&&e[i].f)
					d[e[i].t]=d[x]+1,q[++tl]=e[i].t;
		}
		return d[ed];
	}
	int dfs(int u,int v,int w){
		if(u==v)return w;int ret=0;
		for(int i=head[u];i;i=e[i].nxt){
			if(d[e[i].t]==d[u]+1&&e[i].f){
				int f=dfs(e[i].t,v,min(w-ret,e[i].f));
				e[i].f-=f,e[i^1].f+=f,ret+=f;
				if(ret==w)break;
			}
		}
		if(!ret)d[u]=-1;return ret;
	}
	int dinic(){
		int R=0;while(bfs())R+=dfs(st,ed,1000000000);return R;
	}
} nf;
#define add nf.Add
int n,m,a[55],b[55],c[55],l[55],r[55],np[55],mx;
int f(int id,int x){return a[id]*x*x+b[id]*x+c[id];}
int P(int id,int po){return np[id]+po-l[id]+2;}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)
		a[i]=read(),b[i]=read(),c[i]=read();
	for(int i=1;i<=n;i++)
		np[i]=P(i-1,r[i-1]),l[i]=read(),r[i]=read();
	for(int i=1;i<=n;i++)
		for(int j=l[i];j<=r[i];j++)mx=max(mx,f(i,j));
	nf.st=0,nf.ed=1;
	for(int i=1;i<=n;i++){
		add(nf.st,P(i,l[i]-1),1000000000);
		for(int j=l[i];j<=r[i];j++)
			add(P(i,j-1),P(i,j),mx-f(i,j));
		add(P(i,r[i]),nf.ed,1000000000);
	}
	for(int i=1,u,v,d;i<=m;i++){
		u=read(),v=read(),d=read();
		for(int j=max(l[v]+d-1,l[u]-1);j<=min(r[v]+d,r[u]);j++)
			add(P(u,j),P(v,j-d),1000000000);
	}
	printf("%d\n", mx*n-nf.dinic());
	return 0;
}
