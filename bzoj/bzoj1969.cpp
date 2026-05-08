#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,Q,edf[100005],edt[100005];
#define MP make_pair
map<pair<int,int>,bool> mp,Mp;
struct query{
	int op,x,y;
}q[40005];
struct edge{
	int t,nxt;
}E[200005],e[60005];
int head[30005],eot,Head[30005],Eot;
void Add(int u,int v){
	E[++Eot]=(edge){v,Head[u]};Head[u]=Eot;
	E[++Eot]=(edge){u,Head[v]};Head[v]=Eot;
}
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
bool vis[30005];
void dfs(int x){
	vis[x]=1;for(int i=Head[x];i;i=E[i].nxt)if(!vis[E[i].t])
		Mp[MP(x,E[i].t)]=Mp[MP(E[i].t,x)]=1,add(x,E[i].t),dfs(E[i].t);
}
int fa[30005],siz[30005],dep[30005],son[30005];
void dfs1(int x){
	siz[x]=1,dep[x]=dep[fa[x]]+1;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].t!=fa[x]){
		fa[e[i].t]=x,dfs1(e[i].t),siz[x]+=siz[e[i].t];
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
int top[30005],in[30005],idx;
void dfs2(int x,int Top){
	top[x]=Top,in[x]=++idx;if(!son[x])return;dfs2(son[x],Top);
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x]&&e[i].t!=son[x])dfs2(e[i].t,e[i].t);
}
struct seg_tree{
	int sum,lazy;
}s[120005];
#define lid id<<1
#define rid lid|1
void build(int id,int l,int r){
	s[id].sum=r-l+1,s[id].lazy=0;if(l==r)return;
	int mid=(l+r)>>1;build(lid,l,mid);build(rid,mid+1,r);
}
void pushdown(int id){
	s[id].lazy=0,s[lid].sum=0,s[lid].lazy=1,s[rid].sum=0,s[rid].lazy=1;
}
void modify(int id,int l,int r,int ml,int mr){
	if(l==ml&&r==mr){s[id].sum=0,s[id].lazy=1;return;}
	if(s[id].lazy)pushdown(id);int mid=(l+r)>>1;
	if(mid>=mr)modify(lid,l,mid,ml,mr);else
	if(mid<ml)modify(rid,mid+1,r,ml,mr);else
	modify(lid,l,mid,ml,mid),modify(rid,mid+1,r,mid+1,mr);
	s[id].sum=s[lid].sum+s[rid].sum;
}
int query(int id,int l,int r,int ql,int qr){
	if(l==ql&&r==qr)return s[id].sum;
	if(s[id].lazy)pushdown(id);int mid=(l+r)>>1;
	if(mid>=qr)return query(lid,l,mid,ql,qr);else
	if(mid<ql)return query(rid,mid+1,r,ql,qr);else
	return query(lid,l,mid,ql,mid)+query(rid,mid+1,r,mid+1,qr);
}
void change(int x,int y){
	for(;top[x]!=top[y];x=fa[top[x]]){
		if(dep[top[x]]<dep[top[y]])x^=y^=x^=y;
		modify(1,1,idx,in[top[x]],in[x]);
	}
	if(x!=y){
		if(dep[x]<dep[y])x^=y^=x^=y;
		modify(1,1,idx,in[son[y]],in[x]);
	}
}
int ask(int x,int y){
	int ret=0;
	for(;top[x]!=top[y];x=fa[top[x]]){
		if(dep[top[x]]<dep[top[y]])x^=y^=x^=y;
		ret+=query(1,1,idx,in[top[x]],in[x]);
	}
	if(x!=y){
		if(dep[x]<dep[y])x^=y^=x^=y;
		ret+=query(1,1,idx,in[son[y]],in[x]);
	}
	return ret;
}
int ans[40005],Ans;
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++)edf[i]=read(),edt[i]=read();
	for(int op;;){
		op=read();if(op==-1)break;
		q[++Q].op=op,q[Q].x=read(),q[Q].y=read();
		if(!op)mp[MP(q[Q].x,q[Q].y)]=mp[MP(q[Q].y,q[Q].x)]=1;
	}
	for(int i=1;i<=m;i++)
		if(!mp.count(MP(edf[i],edt[i])))Add(edf[i],edt[i]);
	dfs(1),dfs1(1),dfs2(1,1),build(1,1,idx);
	for(int i=1;i<=m;i++)
		if(!mp[MP(edf[i],edt[i])]&&!Mp[MP(edf[i],edt[i])])
			change(edf[i],edt[i]);
	for(int i=Q;i>=1;i--)
		q[i].op?ans[++Ans]=ask(q[i].x,q[i].y):change(q[i].x,q[i].y);
	for(int i=Ans;i>=1;i--)printf("%d\n", ans[i]);
	return 0;
}
