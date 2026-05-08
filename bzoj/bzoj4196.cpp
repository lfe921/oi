#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace Segment_Tree{
	struct seg_tree{
		int sum,tag;
	}s[400005];
	#define lid id<<1
	#define rid lid|1
	void pushdown(int id,int l,int r){
		if(s[id].tag==-1)return;int mid=(l+r)>>1; 
		s[lid].sum=s[id].tag*(mid-l+1);
		s[rid].sum=s[id].tag*(r-mid);
		s[lid].tag=s[rid].tag=s[id].tag,s[id].tag=-1;
	}
	void modify(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){s[id].tag=v,s[id].sum=v*(r-l+1);return;}
		pushdown(id,l,r);int mid=(l+r)>>1;
		if(mid>=mr)modify(lid,l,mid,ml,mr,v);else
		if(mid<ml)modify(rid,mid+1,r,ml,mr,v);else
		modify(lid,l,mid,ml,mid,v),modify(rid,mid+1,r,mid+1,mr,v);
		s[id].sum=s[lid].sum+s[rid].sum;
	}
	int query(int id,int l,int r,int ql,int qr){
		if(l==ql&&r==qr)return s[id].sum;
		pushdown(id,l,r);int mid=(l+r)>>1;
		if(mid>=qr)return query(lid,l,mid,ql,qr);else
		if(mid<ql)return query(rid,mid+1,r,ql,qr);else
		return query(lid,l,mid,ql,mid)+query(rid,mid+1,r,mid+1,qr);
	}
	void build(int id,int l,int r){
		s[id].tag=-1;if(l==r)return;
		int mid=(l+r)>>1;
		build(lid,l,mid);
		build(rid,mid+1,r);
	}
}
using namespace Segment_Tree;
namespace Tree{
	int n,head[100005],eot;
	struct edge{
		int t,nxt;
	}e[200005];
	void add(int u,int v){
		e[++eot]=(edge){v,head[u]};head[u]=eot;
	}
	int fa[100005],dep[100005],siz[100005],son[100005];
	void dfs1(int x){
		dep[x]=dep[fa[x]]+1,siz[x]=1;
		for(int i=head[x];i;i=e[i].nxt){
			dfs1(e[i].t);siz[x]+=siz[e[i].t];
			if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
		}
	}
	int in[100005],out[100005],idx,top[100005];
	void dfs2(int x,int Top){
		top[x]=Top,in[x]=++idx;
		if(son[x])dfs2(son[x],Top);
		for(int i=head[x];i;i=e[i].nxt)
			if(e[i].t!=son[x])dfs2(e[i].t,e[i].t);
		out[x]=idx;
	}
}
using namespace Tree;
int main(){
	n=read();char S[10];
	for(int i=2;i<=n;i++)
		fa[i]=read()+1,add(fa[i],i);
	dfs1(1),dfs2(1,1),build(1,1,n);
	for(int m=read(),x,ret;m--;){
		scanf("%s", S),x=read()+1;
		if(S[0]=='i'){
			for(ret=0;x;modify(1,1,n,in[top[x]],in[x],1),x=fa[top[x]])
				ret+=(in[x]-in[top[x]]+1)-query(1,1,n,in[top[x]],in[x]);
			printf("%d\n", ret);
		}
		else {
			printf("%d\n", query(1,1,n,in[x],out[x]));
			modify(1,1,n,in[x],out[x],0);
		}
	}
	return 0;
}
