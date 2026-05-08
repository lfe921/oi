#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	#define get getchar
//	inline char get(){
//		static char C[10000000],*l=C,*r=C;
//		return l==r&&(r=(l=C)+fread(C,1,10000000,stdin),l==r)?EOF:*l++;
//	}
	template<typename Ty> inline void read(Ty &x) {
		x=0;int f=0;char ch=get();for(;ch<48||ch>57;ch=get())f|=ch=='-';
		for(;ch>47&&ch<58;ch=get())x=(x<<1LL)+(x<<3LL)+ch-'0';x=f?-x:x;
	}
	inline void print(int x){
		static int A[12];int Top=0;
		if(x==0){puts("0");return;}
		for(;x;x/=10)A[++Top]=x%10;
		for(;Top;putchar(A[Top--]+'0'));putchar(10);
	}
	int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
	int exgcd(int a,int b,int &x,int &y){
		if(b==0){x=1;y=0;return a;}int ret=exgcd(b,a%b,y,x);y-=a/b*x;return ret;
	}
	#define mod 1000000007
	#define inf 0x3f3f3f3f
	ll Q_P(ll x,int y){
		ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;
	}
	ll Mul(ll x,ll y){return x*y%mod;}
	template<typename Ty> inline void Inc(Ty &x,Ty y){x+=y;x=x<mod?x:x-mod;}
	template<typename Ty> inline void Dec(Ty &x,Ty y){x-=y;x=x<0?x+mod:x;}
	template<typename Ty> inline void updmax(Ty &x,Ty y){x=x>y?x:y;}
	template<typename Ty> inline void updmin(Ty &x,Ty y){x=x<y?x:y;}
	template<typename Ty> inline int Max(Ty x,Ty y){return x>y?x:y;}
	template<typename Ty> inline int Min(Ty x,Ty y){return x<y?x:y;}
	template<typename Ty> inline bool chkmax(Ty &x,Ty y){return x<y?x=y,1:0;}
	template<typename Ty> inline bool chkmin(Ty &x,Ty y){return x>y?x=y,1:0;}
}
using namespace Super;
#define int long long
int typ,n,Q,head[200005],eot,p[200005];
struct edge{
	int t,nxt,w;
}e[400005];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
int fa[200005],son[200005],siz[200005],dep[200005];
int val[200005],dis[200005],sumd[200005];
void dfs1(int x){
	dep[x]=dep[fa[x]]+1,siz[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;fa[e[i].t]=x;
		dis[e[i].t]=dis[x]+e[i].w,dfs1(e[i].t);
		siz[x]+=siz[e[i].t],val[e[i].t]=e[i].w;
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
int top[200005],in[200005],idx,q[200005];
void dfs2(int x,int Top){
	top[x]=Top,in[x]=++idx,q[idx]=x,sumd[x]=sumd[fa[x]]+dis[p[x]];
	if(!son[x])return;dfs2(son[x],Top);
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x]&&e[i].t!=son[x])dfs2(e[i].t,e[i].t);
}
int lca(int x,int y){
	for(;top[x]!=top[y];x=fa[top[x]])
		if(dep[top[x]]<dep[top[y]])swap(x,y);
	return dep[x]>dep[y]?y:x;
}
int sum[800005];
#define lid id<<1
#define rid lid|1
void build(int id,int l,int r){
	if(l==r){sum[id]=val[q[l]];return;}
	int mid=(l+r)>>1;build(lid,l,mid);
	build(rid,mid+1,r);sum[id]=sum[lid]+sum[rid];
}
struct JZM_tree{
	int ls,rs,add,sum;
}s[16000005];
#define Ls s[x].ls
#define Rs s[x].rs
int root[200005],sz;
void insert(int &x,int pre,int id,int l,int r,int ml,int mr,int mnid){
	if(x<=mnid)x=++sz,s[x]=s[pre];
	if(l==ml&&r==mr){s[x].add++,s[x].sum=s[Ls].sum+s[Rs].sum+s[x].add*sum[id];return;}
	int mid=(l+r)>>1;
	if(mid>=mr)insert(Ls,s[pre].ls,lid,l,mid,ml,mr,mnid);else
	if(mid<ml)insert(Rs,s[pre].rs,rid,mid+1,r,ml,mr,mnid);else
	insert(Ls,s[pre].ls,lid,l,mid,ml,mid,mnid),insert(Rs,s[pre].rs,rid,mid+1,r,mid+1,mr,mnid);
	s[x].sum=s[Ls].sum+s[Rs].sum+s[x].add*sum[id];
}
int query(int x,int id,int l,int r,int ql,int qr,int Add){
	if(l==ql&&r==qr)return sum[id]*Add+s[x].sum;Add+=s[x].add;int mid=(l+r)>>1;
	if(mid>=qr)return query(Ls,lid,l,mid,ql,qr,Add);else
	if(mid<ql)return query(Rs,rid,mid+1,r,ql,qr,Add);else
	return query(Ls,lid,l,mid,ql,mid,Add)+query(Rs,rid,mid+1,r,mid+1,qr,Add);
}
void dfs(int x){
	for(int y=p[x],mnid=sz;y;y=fa[top[y]])
		insert(root[x],root[fa[x]],1,1,n,in[top[y]],in[y],mnid);
	for(int i=head[x];i;i=e[i].nxt)if(e[i].t!=fa[x])dfs(e[i].t);
}
int Dis(int x,int y){
	int ret=0;for(x=root[x];y;y=fa[top[y]])
		ret+=query(x,1,1,n,in[top[y]],in[y],0);
	return ret;
}
int D(int x,int y){return sumd[x]+dis[y]*dep[x]-(Dis(x,y)<<1);}
signed main(){
	read(typ),read(n),read(Q);
	for(int i=1,u,v,w;i<n;i++)
		read(u),read(v),read(w),add(u,v,w);
	for(int i=1;i<=n;i++)read(p[i]);
	dfs1(1),dfs2(1,1),build(1,1,n),dfs(1);
	for(int ans=0,u,v,x,y;Q--;){
		read(u),u^=(ans*typ),read(v),v^=(ans*typ);
		y=lca(u,v),read(x),x^=(ans*typ);
		printf("%lld\n", ans=D(u,x)+D(v,x)-D(y,x)-D(fa[y],x));
	}
	return 0;
}
