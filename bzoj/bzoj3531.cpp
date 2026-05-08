#include<bits/stdc++.h>
#define ll long long
#define swp(x,y) x^=y^=x^=y
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,Q,w[100005],c[100005],head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[100005],son[100005],siz[100005],dep[100005];
void dfs1(int x,int pa){
	fa[x]=pa,siz[x]=1,dep[x]=dep[pa]+1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		dfs1(e[i].t,x);siz[x]+=siz[e[i].t];
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
int in[100005],dfn,top[100005];
void dfs2(int x,int topp){
	in[x]=++dfn,top[x]=topp;
	if(!son[x])return;dfs2(son[x],topp);
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=fa[x]&&e[i].t!=son[x])dfs2(e[i].t,e[i].t);
	}
}
struct president_tree{
	int ls,rs,sum,mx;
}s[4000005];
int sz,root[100005];
void modify(int &id,int l,int r,int po,int v){
	if(!id)id=++sz;
	if(l==r){s[id].sum=s[id].mx=v;return;}
	int mid=(l+r)>>1;
	if(po<=mid)modify(s[id].ls,l,mid,po,v);
	else modify(s[id].rs,mid+1,r,po,v);
	s[id].sum=s[s[id].ls].sum+s[s[id].rs].sum;
	s[id].mx=max(s[s[id].ls].mx,s[s[id].rs].mx);
}
int Q_sum(int id,int l,int r,int ql,int qr){
	if(l==ql&&r==qr)return s[id].sum;int mid=(l+r)>>1;
	if(mid>=qr)return Q_sum(s[id].ls,l,mid,ql,qr);else
	if(mid<ql)return Q_sum(s[id].rs,mid+1,r,ql,qr);else
	return Q_sum(s[id].ls,l,mid,ql,mid)+Q_sum(s[id].rs,mid+1,r,mid+1,qr);
}
int Q_mx(int id,int l,int r,int ql,int qr){
	if(l==ql&&r==qr)return s[id].mx;int mid=(l+r)>>1;
	if(mid>=qr)return Q_mx(s[id].ls,l,mid,ql,qr);else
	if(mid<ql)return Q_mx(s[id].rs,mid+1,r,ql,qr);else
	return max(Q_mx(s[id].ls,l,mid,ql,mid),Q_mx(s[id].rs,mid+1,r,mid+1,qr));
}
int main(){
	n=read(),Q=read();
	for(int i=1;i<=n;i++)
		w[i]=read(),c[i]=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs1(1,0);dfs2(1,1);char ss[2];
	for(int i=1;i<=n;i++)
		modify(root[c[i]],1,dfn,in[i],w[i]);
	for(int x,y,ans;Q--;){
		scanf("%s", ss),x=read(),y=read();
		if(ss[0]=='C'){
			if(ss[1]=='C'){
				modify(root[c[x]],1,dfn,in[x],0);
				modify(root[y],1,dfn,in[x],w[x]);
				c[x]=y;
			}
			else {
				modify(root[c[x]],1,dfn,in[x],y);
				w[x]=y;
			}
		}
		else {
			if(ss[1]=='S'){
				int tp1=top[x],tp2=top[y],col=c[x];
				for(ans=0;tp1!=tp2;x=fa[tp1],tp1=top[x]){
					if(dep[tp1]<dep[tp2])swp(x,y),swp(tp1,tp2);
					ans+=Q_sum(root[col],1,dfn,in[tp1],in[x]);
				}
				if(in[x]>in[y])swp(x,y);
				ans+=Q_sum(root[col],1,dfn,in[x],in[y]);
				printf("%d\n", ans);
			}
			else {
				int tp1=top[x],tp2=top[y],col=c[x];
				for(ans=0;tp1!=tp2;x=fa[tp1],tp1=top[x]){
					if(dep[tp1]<dep[tp2])swp(x,y),swp(tp1,tp2);
					ans=max(ans,Q_mx(root[col],1,dfn,in[tp1],in[x]));
				}
				if(in[x]>in[y])swp(x,y);
				ans=max(ans,Q_mx(root[col],1,dfn,in[x],in[y]));
				printf("%d\n", ans);
			}
		}
	}
	return 0;
}
/*
5 6
3 1
2 3
1 2
3 3
5 1
1 2
1 3
3 4
3 5
QS 1 5
CC 3 1
QS 1 5
CW 3 3
QS 1 5
QM 2 4
*/
