#include<bits/stdc++.h>
#define int long long
using namespace std;
template<typename T> inline void read(T &x) {
	x=0;bool f=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())f|=ch=='-';
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1LL)+(x<<3LL)+ch-'0';
	x=f?-x:x;
}
int n,Q,A,a[150005],head[150005],eot;
struct edge{
	int t,nxt,w;
}e[300005];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w},head[u]=eot;
	e[++eot]=(edge){u,head[v],w},head[v]=eot;
}
int dis[150005],id[150005],idx,mnd[20][300005],Log2[300005];
void dfs(int x,int pa){
	id[x]=++idx,mnd[0][idx]=dis[x];
	for(int i=head[x];i;i=e[i].nxt)if(e[i].t!=pa)
		dis[e[i].t]=dis[x]+e[i].w,dfs(e[i].t,x),mnd[0][++idx]=dis[x];
}
int root,siz[150005],mxsiz[150005],Siz;
bool vis[150005];
void getroot(int x,int pa){
	siz[x]=1,mxsiz[x]=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(vis[e[i].t]||e[i].t==pa)continue;
		getroot(e[i].t,x),siz[x]+=siz[e[i].t];
		mxsiz[x]=max(mxsiz[x],siz[e[i].t]);
	}
	mxsiz[x]=max(mxsiz[x],Siz-siz[x]);
	if(mxsiz[x]<mxsiz[root])root=x;
}
int fa[150005];
int dist(int x,int y){
	int X=id[x],Y=id[y];if(X>Y)X^=Y^=X^=Y;int lg=Log2[Y-X+1];
	int lca=min(mnd[lg][X],mnd[lg][Y-(1<<lg)+1]);return dis[x]+dis[y]-(lca<<1);
}
struct node{
	int age,s1,s2,s3;
	//s1:子树中某一个点到该点的带权距离。
	//s2:子树中某一个点到该点的父亲的带权距离。
	//s3:子树中某一个点的权值。
	//最后排个序，做一遍前缀和。
	inline bool operator < (const node &B) const {return age<B.age;}
};
vector<node> subtree[150005];
void gst(int x,int pa,int poi){//getsubtree
	subtree[poi].push_back((node){a[x],dist(x,poi),fa[poi]?dist(x,fa[poi]):0,1});
	for(int i=head[x];i;i=e[i].nxt)if(e[i].t!=pa&&!vis[e[i].t])gst(e[i].t,x,poi);
}
void solve(int x,int pa){
	fa[x]=pa,vis[x]=1;int _siz=Siz;
	gst(x,0,x),subtree[x].push_back((node){-1,0,0,0});//加一个下界
	sort(subtree[x].begin(),subtree[x].end());
	for(int i=0,S=subtree[x].size()-1;i<S;i++){
		subtree[x][i+1].s1+=subtree[x][i].s1;
		subtree[x][i+1].s2+=subtree[x][i].s2;
		subtree[x][i+1].s3+=subtree[x][i].s3;
	}
	for(int i=head[x];i;i=e[i].nxt)if(!vis[e[i].t]){
		Siz=siz[e[i].t]>siz[x]?_siz-siz[x]:siz[e[i].t];
		root=0,getroot(e[i].t,0),solve(root,x);
	}
}
int query(int x,int l,int r,int poi){
	vector<node>::iterator it1=upper_bound(subtree[x].begin(),subtree[x].end(),(node){l-1,0,0,0});--it1;
	vector<node>::iterator it2=upper_bound(subtree[x].begin(),subtree[x].end(),(node){r  ,0,0,0});--it2;
	int s1=(*it2).s1-(*it1).s1,s2=(*it2).s2-(*it1).s2,s3=(*it2).s3-(*it1).s3;
	int tmp=s1+(x==poi?0:dist(x,poi)*s3);return fa[x]?tmp+query(fa[x],l,r,poi)-s2-dist(fa[x],poi)*s3:tmp;
}
signed main(){
	read(n),read(Q),read(A);
	for(int i=1;i<=n;i++)read(a[i]);
	for(int i=1,u,v,w;i<n;i++)
		read(u),read(v),read(w),add(u,v,w);
	dfs(1,0);for(int i=2;i<=idx;i++)Log2[i]=Log2[i>>1]+1;
	for(int j=1;j<=Log2[idx];j++)
		for(int i=1,u=idx-(1<<j)+1;i<=u;i++)
			mnd[j][i]=min(mnd[j-1][i],mnd[j-1][i+(1<<(j-1))]);
	root=0,mxsiz[root]=n+1,Siz=n,getroot(1,0),solve(root,0);
	for(int x,l,r,ans=0;Q--;printf("%lld\n", ans=query(x,l,r,x))){
		read(x),read(l),read(r),l=(l+ans)%A,r=(r+ans)%A;if(l>r)l^=r^=l^=r;
	}
	return 0;
}
