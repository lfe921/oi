#include<bits/stdc++.h>
#include<set>
#define _ 100005
#define __ 400005
#define ___ 10000005
#define M_P make_pair
#define pii pair<int,int>
#define itrt set<pii>::iterator
#define mst(a) memset(a,0,sizeof(a))
#define add(u,v) e[++eot]=(edge){v,head[u]},head[u]=eot
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,a[_],eot,head[_];
struct edge{
	int t,nxt;
}e[__];
int dep[_],f[_][25],in[_],out[_],dfn;
void dfs(int x){
//	cout<<"dfs:: "<<x<<" "<<f[x][0]<<endl;
	dep[x]=dep[f[x][0]]+1,in[x]=++dfn;
	for(int i=1;i<=20;i++)
		f[x][i]=f[f[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt)
		f[e[i].t][0]=x,dfs(e[i].t);
	out[x]=++dfn;
}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	if(dep[u]>dep[v])for(int i=20;i>=0;i--)	
		if(dep[f[u][i]]>=dep[v])u=f[u][i];
	if(u==v)return u;
	for(int i=20;i>=0;i--)
		if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
	return f[u][0];
}
set<pii> st[_];
struct JZM_tree{
	int ls,rs,sum;
}s[___];
int sz,root[_];
void build(int &id,int l,int r){
	id=++sz;s[id].sum=0;
	if(l==r)return;
	int mid=(l+r)>>1;
	build(s[id].ls,l,mid);
	build(s[id].rs,mid+1,r);
}
void ins(int lst,int &now,int l,int r,int deeeep,int v){
	now=++sz;s[now]=s[lst];s[now].sum+=v;
	if(l==r)return;int mid=(l+r)>>1;
	if(mid>=deeeep)ins(s[lst].ls,s[now].ls,l,mid,deeeep,v);
	else ins(s[lst].rs,s[now].rs,mid+1,r,deeeep,v);
}
int query(int id,int l,int r,int ql,int qr){
//	cout<<"query:: "<<id<<" "<<l<<" "<<r<<" "<<ql<<" "<<qr<<endl;
	if(!id)return 0;
	if(l==ql&&qr==r)return s[id].sum;
	int mid=(l+r)>>1;
	if(mid>=qr)return query(s[id].ls,l,mid,ql,qr);
	else if(mid<ql)return query(s[id].rs,mid+1,r,ql,qr);
	else return query(s[id].ls,l,mid,ql,mid)+query(s[id].rs,mid+1,r,mid+1,qr);
}
int sort_[_];
bool cmp(int aa,int bb){return dep[aa]<dep[bb];}
int main(){
	for(int T=read(),ans=0;T--;mst(head),ans=0){
		n=read(),m=read(),eot=0,dfn=0,sz=0;
		for(int i=1;i<=n;i++)a[i]=read();
		for(int i=1,f_;i<n;i++)f_=read(),add(f_,i+1);
	//	for(int i=1;i<=eot;i++)cout<<"edge: "<<e[i].t<<endl;
		dfs(1);for(int i=1;i<=n;i++)st[i].clear();
		for(int i=1;i<=n;i++)sort_[i]=i;
		sort(sort_+1,sort_+1+n,cmp);
		build(root[1],1,dfn);
		ins(root[1],root[1],1,dfn,in[sort_[1]],1);
		st[a[sort_[1]]].insert(M_P(in[sort_[1]],1));
		for(int i=2,x,y;i<=n;i++){
			x=sort_[i],y=sort_[i-1];
			ins(root[dep[y]],root[dep[x]],1,dfn,in[x],1);
			if(st[a[x]].empty())st[a[x]].insert(M_P(in[x],x));
			else {
				st[a[x]].insert(M_P(in[x],x));
				itrt tmp,t1,t2;
				tmp=st[a[x]].find(M_P(in[x],x));t1=--tmp;
				tmp=st[a[x]].find(M_P(in[x],x));t2=++tmp;
				if(t1!=st[a[x]].end())
					ins(root[dep[x]],root[dep[x]],1,dfn,in[lca(x,t1->second)],-1);
				if(t2!=st[a[x]].end())
					ins(root[dep[x]],root[dep[x]],1,dfn,in[lca(x,t2->second)],-1);
				if(t1!=st[a[x]].end()&&t2!=st[a[x]].end())
					ins(root[dep[x]],root[dep[x]],1,dfn,in[lca(t1->second,t2->second)],1);
			}
		}
		for(int i=1,x,y;i<=m;i++){
			x=read()^ans,y=read()^ans;
			ans=query(root[min(dep[x]+y,dep[sort_[n]])],1,dfn,in[x],out[x]);
			printf("%d\n", ans);
		}
	}
	return 0;
}
/*
2
5 8
1 3 3 2 2
1 1 3 3
1 0
0 0
3 0
1 3
2 1
2 0
6 2
4 1
5 8
1 3 3 2 2
1 1 3 3
1 0
0 0
3 0
1 3
2 1
2 0
6 2
4 1
*/
