#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}

//--------dinic--------//
int n,m,eot,head[855],st,ed;
struct edge{
	int t,nxt,w;
}e[17005];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
int d[855],q[855];
bool bfs(){
	memset(d,-1,sizeof(d));
	int hd=0,tl=1;q[0]=st,d[st]=1;
	while(hd!=tl){
		int now=q[hd++];
		for(int i=head[now];i!=-1;i=e[i].nxt){
			if(d[e[i].t]==-1&&e[i].w)
				d[e[i].t]=d[now]+1,q[tl++]=e[i].t;
		}
	}
	return d[ed]!=-1;
}
int dfs(int u,int v,int w){
//	cout<<"dfs_"<<u<<" "<<v<<" "<<w<<endl;
	if(u==v)return w;int ret=0;
	for(int i=head[u];i!=-1;i=e[i].nxt){
		if(d[e[i].t]==d[u]+1&&ret<w&&e[i].w){
			int flow=dfs(e[i].t,v,min(w-ret,e[i].w));
			e[i].w-=flow,e[i^1].w+=flow,ret+=flow;
		}
	}
	if(!ret)d[u]=-2;
	return ret;
}
int dinic(){
	int ret=0;
	while(bfs())ret+=dfs(st,ed,2147483647);
	return ret;
}
//--------dinic--------//

bool tag[855];
int que[855],a[855][855],tmp[855];
void dfs(int x){
	tag[x]=1;
	for(int i=head[x];i!=-1;i=e[i].nxt)
		if(!tag[e[i].t]&&e[i].w)dfs(e[i].t);
}
void reset(){
	for(int i=0;i<=eot;i+=2)
		e[i].w=e[i^1].w=(e[i].w+e[i^1].w)>>1;
}
void cdq(int l,int r){
//	cout<<"cdq_"<<l<<" "<<r<<endl;
	if(l==r)return;
	st=que[l],ed=que[r];
	reset();int flow=dinic();
//	cout<<"cdq_finished1"<<endl;
	memset(tag,0,sizeof(tag));
	dfs(st);int tp1=l,tp2=r;
	for(int i=1;i<=n;i++)if(tag[i])
		for(int j=1;j<=n;j++)if(!tag[j])
			a[i][j]=a[j][i]=min(a[i][j],flow);
	for(int i=l;i<=r;i++){
		if(tag[que[i]])tmp[tp1++]=que[i];
		else tmp[tp2--]=que[i];
	}
	for(int i=l;i<=r;i++)que[i]=tmp[i];
	cdq(l,tp1-1);cdq(tp2+1,r);
}
int ans[810005],topp;
int lower_main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),eot=-1;
	memset(head,-1,sizeof(head));
	for(int i=1,u,v,w;i<=m;i++)
		u=read(),v=read(),w=read(),add(u,v,w);
	for(int i=1;i<=n;i++)que[i]=i;
	memset(a,127,sizeof(a));
//	cout<<"finish1"<<endl;
	cdq(1,n);int ret=0;
//	cout<<"finish2"<<endl;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			ans[++topp]=a[i][j];
	sort(ans+1,ans+1+topp);
	for(int i=1;i<=topp;i++)
		if(ans[i]!=ans[i-1])ret++;
	printf("%d\n", ret);
	return 0;
}
int mian=lower_main();
int main(){}
