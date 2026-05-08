/*有错
#include<iostream>
#include<cstdio>
#include<cstdlib>
#define ll long long
#define lid id>>1
#define rid lid|1
#define maxn 100005
using namespace std;
int read(){
	int sum=0,f=1;char ch;
	while (ch<'0'||ch>'9') {ch=getchar();if(ch=='-')f=-1;}
    while (ch>='0'&&ch<='9'){sum=sum*10+ch-'0';ch=getchar();}
    return sum*f;
}
struct edge{int t,nxt;}e[100005];
int head[100005],tot,a[100005],mod;
void add(int f,int t){e[++tot].nxt=head[f];e[tot].t=t;head[f]=tot;}
struct seg{int l,r,sum,lazy;}c[400005];
void ret(int id){c[id].sum=c[lid].sum+c[rid].sum;}
void build(int id,int l,int r){
	if(c[id].l==c[id].r){c[id].sum=a[l];return;}
	int mid=(c[id].l+c[id].r)>>1;
	build(lid,l,mid);build(rid,mid+1,r);ret(id);
}
void pushdown(int id,int lad,int rad){
	if(c[id].lazy&&c[id].l!=c[id].r){
		c[lid].lazy+=c[id].lazy;c[rid].lazy+=c[id].lazy;
		c[lid].sum+=c[lid].lazy*lad;
		c[rid].sum+=c[rid].lazy*rad;
		c[id].lazy=0;
	}
}
void modify(int id,int l,int r,int val){
	if (c[id].l>=l&&c[id].r<=r){
		c[id].sum+=val*(c[id].r-c[id].l+1);
		c[id].lazy+=val;	return;
    }int mid=(c[id].l+c[id].r)>>1;
	pushdown(id,mid-c[id].l+1,c[id].r-mid);
    if(mid>=l) modify(lid,l,r,val);
    if(mid<r)  modify(rid,l,r,val);
	ret(id);
}
ll query(int id,int l,int r){
	if(c[id].l>=l&&c[id].r<=r) return c[id].sum%mod;
	ll ans=0,mid=(c[id].l+c[id].r)>>1;
	pushdown(id,mid-c[id].l+1,c[id].r-mid);
	if(mid>=l) ans=max(ans,query(lid,l,r));
	if(mid<r)  ans=max(ans,query(rid,l,r));
	ret(id);	return ans;
}
int son[maxn];//存重儿子
int size[maxn];//存往下有几个节点
int fa[maxn],top[maxn];//父亲与所在链的顶端结点
int dep[maxn];//深度
int ti[maxn],dfs_clock;//时间戳
//void dfs1(int u,int pa,int depth){
//	dep[u]=depth;fa[u]=pa;son[u]=0;size[u]=1;
//	for(int i=head[u];i;i=e[i].nxt){
//		if(e[i].t!=pa){
//			dfs1(e[i].t,u,depth+1);
//			size[u]+=size[e[i].t];
//			if(size[son[u]]<size[e[i].t])son[u]=e[i].t;
//		}
//	}
//}
//void dfs2(int u,int pa){
//	ti[u]=++dfs_clock;top[u]=pa;
//	if(son[u]!=0)dfs2(son[u],pa);
//	for(int i=head[u];i;i=e[i].nxt)
//	if(e[i].t!=fa[u]&&e[i].t!=son[u])
//	dfs2(e[i].t,e[i].t);
//}
void dfs1(long long u,long long f){
    fa[u]=f;  size[u]=1;
    for (long long i=head[u];i!=0;i=e[i].nxt){
        if (fa[u]!=e[i].t){
            dep[e[i].t]=dep[u]+1;
            dfs1(e[i].t,u);
            if (son[u]==0||size[son[u]]<size[e[i].t]) son[u]=e[i].t;
            size[u]+=size[e[i].t];
        }
    }
}
void dfs2(long long u,long long pa){
    top[u]=pa;
    ti[u]=++dfs_clock;
    if (son[u]==0) return;
	dfs2(son[u],pa);
    for (long long i=head[u];i;i=e[i].nxt)
    	if (e[i].t!=fa[u]&&e[i].t!=son[u])
			dfs2(e[i].t,e[i].t);
}
//以下是四步操作
void lianadd(){
	int x=read(),y=read(),val=read();
	int tpx=top[x],tpy=top[y];
	while(tpx!=tpy){
		if(dep[tpx]<dep[tpy])swap(x,y),swap(tpx,tpy);
		modify(1,ti[tpx],ti[x],val);
		x=fa[tpx];tpx=top[x];
	}
	if(dep[x]<dep[y])swap(x,y);
	modify(1,ti[y],ti[x],val);
}
void lianask(){
	int l=read(),r=read(),ans=0;
	int tl=top[l],tr=top[r];
	while(tl!=tr){
		if(dep[tl]<dep[tr])swap(l,r),swap(tl,tr);
		(ans+=query(1,ti[tl],ti[l]))%=mod;
		l=fa[tl];tl=top[tl];
	}
	if(dep[l]<dep[r])swap(l,r);
	(ans+=query(1,ti[r],ti[l]))%=mod;
	printf("%d\n", ans);
}
int main(){
	int n=read(),m=read(),root=read();mod=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<n;i++){
		int ff=read(),tt=read();
		add(ff,tt);add(tt,ff);
	}
	dep[root]=1;
	dfs1(root,0);
	dfs2(root,root);
	build(1,1,n);
	while(m--){
		int check=read();
		if(check==1)lianadd();
		else if(check==2)lianask();
		else if(check==3){
			int x=read(),val=read();
			modify(1,ti[x],ti[x]+size[x]-1,val);
		}
		else{
			int x=read();
			printf("%lld\n", query(1,ti[x],ti[x]+size[x]-1)%mod);
		}
	}
	return 0;
}*/
/*标程
#include<iostream>
#include<cstdio>
using namespace std;
struct edge{long long to,next;}e[200010];
long long n,m,root,mode,len,tot;
long long a[100010],tree[400010],lazy[400010];
long long head[100010],real[100010],id[100010];
long long fa[100010],hson[100010],dep[100010],size[100010],top[100010];
long long read(){
    long long sum=0;char ch=getchar();
    while (ch<'0'||ch>'9') ch=getchar();
    while (ch>='0'&&ch<='9'){sum=sum*10+ch-'0';ch=getchar();}
    return sum;
}
void add(long long u,long long v){e[++len].to=v;e[len].next=head[u];head[u]=len;}
void pushup(long long rt){tree[rt]=tree[rt<<1]+tree[rt<<1|1];}
void pushdown(long long rt,long long ln,long long rn){
    if (lazy[rt]){
        tree[rt<<1]+=lazy[rt]*ln;  tree[rt<<1|1]+=lazy[rt]*rn;
        lazy[rt<<1]+=lazy[rt];  lazy[rt<<1|1]+=lazy[rt];
        lazy[rt]=0;
    }
}
void build(long long l,long long r,long long rt){//建树
    if (l==r) {tree[rt]=a[real[l]];return;}
    long long mid=(l+r)>>1;
    build(l,mid,rt<<1);  build(mid+1,r,rt<<1|1);
    pushup(rt);
}
void update(long long l,long long r,long long rt,long long left,long long right,long long c){
    if (l>=left&&r<=right){
        tree[rt]+=c*(r-l+1);
        lazy[rt]+=c; return;
    }long long mid=(l+r)>>1;
    pushdown(rt,mid-l+1,r-mid);
    if (mid>=left) update(l,mid,rt<<1,left,right,c);
    if (mid+1<=right) update(mid+1,r,rt<<1|1,left,right,c);
    pushup(rt);
}
long long query(long long l,long long r,long long rt,long long left,long long right){//询问操作
    if (l>=left&&r<=right)  return tree[rt]%mode;
    long long mid=(l+r)>>1,ans=0;
    pushdown(rt,mid-l+1,r-mid);
    if (mid>=left) ans=(ans+query(l,mid,rt<<1,left,right))%mode;
    if (mid+1<=right) ans=(ans+query(mid+1,r,rt<<1|1,left,right))%mode;
    pushup(rt);
    return ans;
}
void dfs1(long long u,long long f){
    fa[u]=f;  size[u]=1;
    for (long long i=head[u];i!=0;i=e[i].next){
        long long v=e[i].to;
        if (fa[u]!=v){
            dep[v]=dep[u]+1;
    		dfs1(v,u);
            if (hson[u]==0||size[hson[u]]<size[v]) hson[u]=v;
            size[u]+=size[v];
        }
    }
}
void dfs2(long long u,long long anc){
    top[u]=anc;  id[u]=++tot;  real[tot]=u;
    if (hson[u]==0) return;
    dfs2(hson[u],anc);
    for (long long i=head[u];i!=0;i=e[i].next){
        long long v=e[i].to;
        if (v!=fa[u]&&v!=hson[u]) dfs2(v,v);
    }
}
void lianadd(){
    long long u=read(),v=read(),w=read();
    long long tu=top[u],tv=top[v];
    while (tu!=tv){
        if (dep[tu]<dep[tv])swap(tu,tv),swap(u,v);
        update(1,n,1,id[tu],id[u],w);
        u=fa[tu];tu=top[u];
    }
    if (dep[u]<dep[v]) swap(u,v);
    update(1,n,1,id[v],id[u],w);
}
void lianask(){
    long long u=read(),v=read();
    long long tu=top[u],tv=top[v],ans=0;
    while (tu!=tv){
        if (dep[tu]<dep[tv])swap(tu,tv),swap(u,v);
        ans=(ans+query(1,n,1,id[tu],id[u]))%mode;
        u=fa[tu];tu=top[u];
    }if (dep[u]<dep[v]) swap(u,v);
    ans=(ans+query(1,n,1,id[v],id[u]))%mode;
    printf("%lld\n",ans);
}
int main(){
    n=read();m=read();root=read();mode=read();
    for (long long i=1;i<=n;i++) a[i]=read();
    for (long long i=1;i<n;i++){
        long long u=read(),v=read();
        add(u,v);add(v,u);
    }dep[root]=1;
    dfs1(root,0);
    dfs2(root,root);
    build(1,n,1);
    for (long long i=1;i<=m;i++){
        long long q=read();
        if (q==1) lianadd();
        else if (q==2) lianask();
        else if (q==3) {long long x=read(),w=read();
    		update(1,n,1,id[x],id[x]+size[x]-1,w);}
        else {long long x=read();
    		printf("%lld\n",query(1,n,1,id[x],id[x]+size[x]-1)%mode);}
    }return 0;
}*/
/*谢天驰
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll Size = 100005;
ll de[Size] , son[Size] , fa[Size] , bel[Size] , pre[Size] , head[Size] , size[Size] ,top[Size] , num=0 ;
ll c[Size];
ll n,m,r,mod;
ll ql,qr,dod,x,y,z;
struct NODE {
	ll sum,add;
} tr[4*Size];
struct EDGE {
	ll to,next;
} edge[2*Size];
ll cnt=0;
ll read() {
	ll x = 0;
	char c=getchar();
	while (c < '0' || c >'9') c = getchar();
	while ('0' <= c && c <= '9') {
		x = x * 10 + c - '0' ;
		c = getchar();
	}
	return x;
}
void adde(ll fr,ll to) {
	edge[++cnt]=(EDGE) {
		to,head[fr]
	};
	head[fr]=cnt;
}
void addedge(ll fr,ll to) {
	adde(fr,to);
	adde(to,fr);
}

void dfs1(ll node,ll fat) {
	fa[node] = fat;
	de[node] = de[fat] + 1;
	size[node] = 1;

	for (ll j = head[node]; j; j = edge[j].next)
		if (edge[j].to!=fat) {
			dfs1(edge[j].to , node );
			if (size[edge[j].to] > size[son[node]] ) son[node] = edge[j].to;
			size[node]+=size[ edge[j].to ];
		}
}
void dfs2(ll node,ll toper) {
	top[node] = toper;
	bel[node] = ++num;//就是正着这个点在序列哪一个
	pre[num] = node;//就是线段树的这个点是原来的那个
	if (size[node] == 1) return;
	dfs2(son[node] , toper );

	for (ll j=head[node] ; j; j=edge[j].next)
		if (edge[j].to!=fa[node] && edge[j].to!=son[node])
			dfs2(edge[j].to,edge[j].to);
}

void up(ll node) {
	tr[node].sum = tr[node*2].sum + tr[node*2+1].sum;
}
void down(ll l,ll r,ll node) {
	ll mid = l + r >> 1;
	tr[node*2].sum += (mid-l+1) * tr[node].add;
	tr[node*2+1].sum += (r-mid) * tr[node].add;

	tr[node*2].add += tr[node].add;
	tr[node*2+1].add += tr[node].add;
	tr[node].add = 0;
}
void  build(ll l,ll r,ll node) {
	if (l==r) {
		tr[node].sum = c[pre[l]];
		return;
	}
	ll mid = l + r >> 1;
	build(l,mid,node*2);
	build(mid+1,r,node*2+1);
	up(node);
}
ll query(ll l,ll r,ll node) {
	if (ql<=l && r <=qr) return tr[node].sum;
	down(l,r,node);
	ll mid=(l+r)>>1,ans=0;
	if (ql <= mid) ans+=query(l,mid,node*2);
	if (mid < qr) ans+=query(mid+1,r,node*2+1);
	return ans;
}
ll modify(ll l,ll r,ll node,ll val) {
	if (ql<=l && r<=qr) {
		tr[node].add+=val;
		tr[node].sum+=(r-l+1)*val;
		return 0;
	}
	down(l,r,node);
	ll mid = (l+r)>>1;
	if (ql <= mid) modify(l,mid,node*2,val);
	if (mid < qr) modify(mid+1,r,node*2+1,val);
	up(node);
}
ll  lca_query(ll u,ll v) {
	ll ans=0;
	ll f1=top[u],f2=top[v];
	while (f1!=f2) {
		if (de[f1] < de[f2]) swap(f1,f2) , swap(u,v);
		ql = bel[f1] , qr = bel[u];
		ans += query(1,n,1);
		u = fa[f1];
		f1=top[u];
	}
	if (de[u] > de[v]) ql=bel[v],qr=bel[u];
	else ql=bel[u],qr=bel[v];
	ans +=query(1,n,1);
	return ans;
}
void  lca_change(ll u,ll v,ll val) {
	ll f1 = top[u],f2=top[v];
	while (f1!=f2) {
		if (de[f1] < de[f2]) swap(f1,f2) , swap(u,v);
		ql = bel[f1],qr = bel[u];
		modify(1,n,1,val);
		u = fa[f1];
		f1=top[u];
	}
	if (de[u] > de[v]) ql=bel[v],qr=bel[u];
	else ql=bel[u],qr=bel[v];
	modify(1,n,1,val);
}
int main() {
	n=read(),m=read(),r=read(),mod=read();//r is root
	for (ll i=1; i<=n; i++) c[i]=read();
	for (ll i=1; i<n; i++) {
		ll fr,to;
		fr=read(),to=read();
		addedge(fr,to);
	}
	dfs1(r,0);
	dfs2(r,r);
	build(1,n,1);
	while (m--) {
		dod=read();
		switch (dod) {
			case 1:
				x=read(),y=read(),z=read();
				lca_change(x,y,z);
				break;
			case 2:
				x=read(),y=read();
				printf("%lld\n",lca_query(x,y)%mod);
				break;
			case 3:
				x=read(),z=read();
				ql = bel[x];
				qr = bel[x] + size[x] - 1;
				modify(1,n,1,z);
				break;
			case 4:
				x=read();
				ql = bel[x];
				qr = bel[x] + size[x] - 1;
				printf("%lld\n",query(1,n,1)%mod);
				break;
			default :
				break;
		}
	}
	return 0;
}
*/
