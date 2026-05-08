#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void adde(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[100005][20],dep[100005],in[100005],out[100005],idx;
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1,in[x]=++idx;
	for(int i=1;i<=17;i++)fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x][0])fa[e[i].t][0]=x,dfs(e[i].t);
	out[x]=idx;
}
int Lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
struct cz{
	int u,v,w,lca,ended;
}q[200005];
int lsh[200005],lxs,a[200005];
int t1[200005],t2[200005];
int c[100005],R,ans[200005],app[100005],App=-1;
void add(int x,int val){
	for(;x<=n;c[x]+=val,x+=(x&-x))if(app[x]!=App)app[x]=App,c[x]=0;
}
int ask(int x){
	for(R=0;x;R+=c[x],x-=(x&-x))if(app[x]!=App)app[x]=App,c[x]=0;return R;
}
void B_S(int lid,int rid,int l,int r){
	if(lid>rid)return;
	if(l==r){
		for(int i=lid;i<=rid;i++)
			if(q[a[i]].ended==-1)ans[a[i]]=l;
		return;
	}
	int mid=(l+r)>>1,tp1=0,tp2=0,num=0;App++;
	for(int i=lid;i<=rid;i++){
		if(q[a[i]].ended>=0){
			if(q[a[i]].w<=mid)t1[++tp1]=a[i];else
			{
				int o=q[a[i]].ended?-1:1;add(in[q[a[i]].lca],-o);
				num+=o,add(in[q[a[i]].u],o),add(in[q[a[i]].v],o);
				if(q[a[i]].lca!=1)add(in[fa[q[a[i]].lca][0]],-o);
				t2[++tp2]=a[i];
			}
		}
		else {
			if(ask(out[q[a[i]].w])-ask(in[q[a[i]].w]-1)==num)
				t1[++tp1]=a[i];else t2[++tp2]=a[i];
		}
	}
	for(int i=1;i<=tp1;i++)a[lid+i-1]=t1[i];
	for(int i=1;i<=tp2;i++)a[lid+tp1-1+i]=t2[i];
	B_S(lid,lid+tp1-1,l,mid),B_S(lid+tp1,rid,mid+1,r);
}
int main(){
	n=read(),m=read(),lsh[++lxs]=-1;
	for(int i=1,u,v;i<n;i++)u=read(),v=read(),adde(u,v);
	dfs(1);
	for(int i=1,typ;i<=m;i++){
		typ=read(),a[i]=i;if(typ==1)typ=read(),q[i]=q[typ],q[i].ended=1;
		else if(typ==2)q[i].ended=-1,q[i].w=read();
		else if(typ==0)q[i].u=read(),q[i].v=read(),
		q[i].w=lsh[++lxs]=read(),q[i].lca=Lca(q[i].u,q[i].v);
	}
	sort(lsh+1,lsh+1+lxs);lxs=unique(lsh+1,lsh+1+lxs)-lsh-1;
	for(int i=1;i<=m;i++)if(q[i].ended!=-1)
		q[i].w=lower_bound(lsh+1,lsh+1+lxs,q[i].w)-lsh;
	B_S(1,m,1,lxs);
	for(int i=1;i<=m;i++)
		if(q[i].ended==-1)printf("%d\n", lsh[ans[i]]);
	return 0;
}
