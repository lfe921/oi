#include<bits/stdc++.h>
#define _ 30005
#define __ 60005
#define ___ 200005
#define inf 2147483647
#define lid id<<1
#define rid lid|1
#define fu(x) (x=-x)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,head[_],eot;
struct edge{
	int t,nxt,w;
}e[__];
void added(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
	e[++eot]=(edge){u,head[v],w};head[v]=eot;
}
int from[_],edgeval[_];
int siz[_],dep[_],son[_],fa[_];
void dfs1(int x){
	dep[x]=dep[fa[x]]+1,siz[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		fa[e[i].t]=x;edgeval[e[i].t]=e[i].w;
		dfs1(e[i].t);siz[x]+=siz[e[i].t];
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
int dfs_clock,in[_],top[_];
void dfs2(int x,int chain_top){
	in[x]=++dfs_clock;
	from[dfs_clock]=edgeval[x];
	top[x]=chain_top;
	if(!son[x])return;
	dfs2(son[x],chain_top);
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		if(e[i].t==son[x])continue;
		dfs2(e[i].t,e[i].t);
	}
}
struct seg_tree{
	int l,r,mn,mx,sum;
	bool spin;//Çø¼ä·­×ª.  
}s[___];
void update(int id){
	s[id].mn=min(s[lid].mn,s[rid].mn);
	s[id].mx=max(s[lid].mx,s[rid].mx);
	s[id].sum=s[lid].sum+s[rid].sum;
}
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r;
	if(l==r){
		s[id].mn=s[id].mx=s[id].sum=from[l];
		return;
	}
	int mid=(l+r)>>1;
	build(lid,l,mid);
	build(rid,mid+1,r);
	update(id);
}
void pushdown(int id){
	if(!s[id].spin)return;
	s[id].spin=0;
	swap(s[lid].mn,s[lid].mx);
	swap(s[rid].mn,s[rid].mx);
	fu(s[lid].mn),fu(s[rid].mn);
	fu(s[lid].mx),fu(s[rid].mx);
	fu(s[lid].sum),fu(s[rid].sum);
	s[lid].spin^=1,s[rid].spin^=1;
}
void modify(int id,int pos,int val){
	pushdown(id);
	if(s[id].l==s[id].r){
		s[id].mn=s[id].mx=s[id].sum=val;
		return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=pos)modify(lid,pos,val);
	else modify(rid,pos,val);
	update(id);
}
void modify_fu(int id,int l,int r){
	pushdown(id);
	if(s[id].l==l&&s[id].r==r){
		s[id].spin^=1;swap(s[id].mn,s[id].mx);
		fu(s[id].mn),fu(s[id].mx),fu(s[id].sum);
		return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)modify_fu(lid,l,r);
	else if(mid<l)modify_fu(rid,l,r);
	else {
		modify_fu(lid,l,mid);
		modify_fu(rid,mid+1,r);
	}
	update(id);
}
int Q_SUM(int id,int l,int r){
	pushdown(id);
	if(s[id].l==l&&s[id].r==r)return s[id].sum;
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)return Q_SUM(lid,l,r);
	else if(mid<l)return Q_SUM(rid,l,r);
	else return Q_SUM(lid,l,mid)+Q_SUM(rid,mid+1,r);
}
int Q_MAX(int id,int l,int r){
	pushdown(id);
	if(s[id].l==l&&s[id].r==r)return s[id].mx;
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)return Q_MAX(lid,l,r);
	else if(mid<l)return Q_MAX(rid,l,r);
	else return max(Q_MAX(lid,l,mid),Q_MAX(rid,mid+1,r));
}
int Q_MIN(int id,int l,int r){
	pushdown(id);
	if(s[id].l==l&&s[id].r==r)return s[id].mn;
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)return Q_MIN(lid,l,r);
	else if(mid<l)return Q_MIN(rid,l,r);
	else return min(Q_MIN(lid,l,mid),Q_MIN(rid,mid+1,r));
}
int u,v,w,ans;
void C(){
	u=read()+1,w=read();
	modify(1,in[u],w);
}
void N(){
	u=read()+1,v=read()+1;
	for(;top[u]!=top[v];u=fa[top[u]]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		modify_fu(1,in[top[u]],in[u]);
	}
	if(u==v)return;
	if(dep[u]<dep[v])swap(u,v);
	modify_fu(1,in[v]+1,in[u]);
}
void S(){
	u=read()+1,v=read()+1,ans=0;
	for(;top[u]!=top[v];u=fa[top[u]]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		ans+=Q_SUM(1,in[top[u]],in[u]);
	}
	if(dep[u]<dep[v])swap(u,v);
	if(u!=v)ans+=Q_SUM(1,in[v]+1,in[u]);
	printf("%d\n", ans);
}
void A(){
	u=read()+1,v=read()+1,ans=-inf;
	for(;top[u]!=top[v];u=fa[top[u]]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		ans=max(ans,Q_MAX(1,in[top[u]],in[u]));
	}
	if(dep[u]<dep[v])swap(u,v);
	if(u!=v)ans=max(ans,Q_MAX(1,in[v]+1,in[u]));
	printf("%d\n", ans);
}
void I(){
	u=read()+1,v=read()+1,ans=inf;
	for(;top[u]!=top[v];u=fa[top[u]]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		ans=min(ans,Q_MIN(1,in[top[u]],in[u]));
	}
	if(dep[u]<dep[v])swap(u,v);
	if(u!=v)ans=min(ans,Q_MIN(1,in[v]+1,in[u]));
	printf("%d\n", ans);
}
int main(){
	n=read();
	for(int i=1;i<n;i++){
		u=read()+1,v=read()+1;
		w=read(),added(u,v,w);
	}
	dfs1(1);dfs2(1,1);
	build(1,1,n);char s[2];
	for(m=read();m;m--){
		scanf("%s", s);
		if(s[0]=='C')C();else
		if(s[0]=='N')N();else
		if(s[0]=='S')S();else
		if(s[1]=='A')A();else
		if(s[1]=='I')I();else
		puts("wxhakioi2018");
	}
	return 0;
}
/*
3
0 1 1
1 2 2
8
SUM 0 2
MAX 0 2
N 0 1
SUM 0 2
MIN 0 2
C 1 3
SUM 0 2
MAX 0 2
*/
