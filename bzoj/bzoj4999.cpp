//法一:(我的做法,但太麻烦了)树链剖分+线段树. 
//法二: fast!!! 树状数组.  
#include<bits/stdc++.h>
#define _ 100005
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,Q,head[_],eot,color[_],ys[_];
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int dep[_],f[_][20],in[_],out[_],dfs_clock;
void dfs(int x,int pa){
	in[x]=++dfs_clock,dep[x]=dep[pa]+1;
	for(int i=1;i<=17;i++)
		f[x][i]=f[f[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		f[e[i].t][0]=x;dfs(e[i].t,x);
	}
	out[x]=dfs_clock;
}
int LCA(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[f[u][i]]>=dep[v])u=f[u][i];
	if(u==v)return u;
	for(int i=17;i>=0;i--)
		if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
	return f[u][0];
}
struct caozuo{
	int a,b,c,ci,ans;
}q1[500005],q2[200005];
int q1top,q2top,ans[200005];
bool cmp1(caozuo A,caozuo B){return A.b==B.b?A.ci<B.ci:A.b<B.b;}
bool cmp2(caozuo A,caozuo B){return A.c==B.c?A.ci<B.ci:A.c<B.c;}
int c[200005],nownum,vis[200005];
void mdf(int x,int v){
	for(int i=x;i<=n;i+=(i&-i)){
		if(vis[i]<nownum)vis[i]=nownum,c[i]=0;c[i]+=v;
	}
}
int ask(int x){
	int ret=0;
	for(int i=x;i;i-=(i&-i)){
		if(vis[i]<nownum)vis[i]=nownum,c[i]=0;ret+=c[i];
	}
	return ret;
}
char s[10];
int main(){
//	freopen("bzoj4999.in","r",stdin);
//	freopen("data.out","w",stdout);
	n=read(),Q=read();
	for(int i=1,x;i<=n;i++){
		x=read(),color[i]=x;
		q1[++q1top]=(caozuo){i,x,1,0,0};
	}
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1,0);
	for(int i=1,u,v,w;i<=Q;i++){
		scanf("%s", s);
		if(s[0]=='C'){
			u=read(),v=read();
			q1[++q1top]=(caozuo){u,color[u],-1,i,0};
			color[u]=v;
			q1[++q1top]=(caozuo){u,v,1,i,0};
		}
		else {
			u=read(),v=read(),w=read();
			q2[++q2top]=(caozuo){u,v,w,i,q2top};
		}
	}
	sort(q1+1,q1+1+q1top,cmp1);
	sort(q2+1,q2+1+q2top,cmp2);
	for(int i=1,p=1;i<=q2top;i++){
	//	cerr<<i<<" "<<q2top;
		while(p<=q1top&&(q1[p].b<q2[i].c||(q1[p].b==q2[i].c&&q1[p].ci<q2[i].ci))){
			nownum=q1[p].b;
		//	cout<<"Modify:: "<<i<<": "<<nownum<<" "<<q2[i].c<<" ummm..."<<q2top<<" "<<in[q1[p].a]<<" "<<out[q1[p].a]+1<<" "<<q1[p].c<<endl;
			mdf(in[q1[p].a],q1[p].c);
			mdf(out[q1[p].a]+1,-q1[p].c);
			p++;
		//	if(i==q2top)cerr<<p<<" "<<q1top<<endl;
		}
	//	cerr<<" wxh"<<endl;
	//	cout<<"pause__"<<i<<" "<<nownum<<" "<<q2[i].c<<" "<<q2[i].ci<<endl;
		if(nownum==q2[i].c){
			int u=q2[i].a,v=q2[i].b,lca=LCA(u,v);
			ans[q2[i].ans]=ask(in[u])+ask(in[v])-ask(in[lca])-ask(in[f[lca][0]]);
		//	cout<<"Ans:: "<<u<<" "<<v<<" "<<lca<<" "<<ans[q2[i.ans]<<endl;
		}
	}
	for(int i=1;i<=q2top;i++)printf("%d\n", ans[i]);
	return 0;
}
