#include<bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int siz[100005],fa[100005],son[100005],dep[100005];
void dfs1(int x){
	siz[x]=1,dep[x]=dep[fa[x]]+1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		fa[e[i].t]=x,dfs1(e[i].t),siz[x]+=siz[e[i].t];
		if(siz[son[x]]<siz[e[i].t])son[x]=e[i].t;
	}
}
int in[100005],top[100005],idx,seq[100005];
void dfs2(int x,int Top){
	in[x]=++idx,top[x]=Top,seq[idx]=x;
	if(!son[x])return;dfs2(son[x],Top);
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=son[x]&&e[i].t!=fa[x])dfs2(e[i].t,e[i].t);
}
struct BIT{
	int c[100005],r;
	inline void add(int x,int v){for(;x<=n;x+=(x&-x))c[x]+=v;}
	inline int ask(int x){for(r=0;x;x-=(x&-x))r+=c[x];return r;}
}cw,cb,c;//c_white,c_black,c
int Col[100005];
void modify(int x,int y,int val,int col){
	if(dep[x]>=dep[y]){
		for(;top[x]!=top[y];x=fa[top[x]]){
			if(col)cb.add(in[top[x]],val),cb.add(in[x]+1,-val);
			else cw.add(in[top[x]],val),cw.add(in[x]+1,-val);
		}
		if(col)cb.add(in[y],val),cb.add(in[x]+1,-val);
		else cw.add(in[y],val),cw.add(in[x]+1,-val);
	}
}
int B_S(int l,int r,int col){
	for(int mid=(l+r)>>1;l<=r;mid=(l+r)>>1){
		if(col)c.ask(r)-c.ask(mid-1)==r-mid+1?r=mid-1:l=mid+1;
		else c.ask(r)-c.ask(mid-1)==0?r=mid-1:l=mid+1;
	}
	return seq[r+1];
}
int Top(int x,int col){
	for(;top[x]!=1;){
		if(col){
			if(in[x]-in[top[x]]+1==c.ask(in[x])-c.ask(in[top[x]]-1)){
				if(Col[fa[top[x]]])x=fa[top[x]];else return top[x];
			}
			else return B_S(in[top[x]],in[x],col);
		}
		else {
			if(0==c.ask(in[x])-c.ask(in[top[x]]-1)){
				if(Col[fa[top[x]]])return top[x];else x=fa[top[x]];
			}
			else return B_S(in[top[x]],in[x],col);
		}
	}
	return B_S(1,in[x],col);
}
int main(){
	n=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs1(1),dfs2(1,1);
	for(int i=1;i<=n;i++){
		Col[i]=1,c.add(i,1);
		cb.add(i,siz[seq[i]]),cb.add(i+1,-siz[seq[i]]);
	}
	cw.add(1,1),m=read();
	for(int cas=1,op,x;cas<=m;cas++){
		op=read(),x=read();
		if(!op){
			if(Col[x])printf("%d\n", cb.ask(in[Top(x,1)]));
			else printf("%d\n", cw.ask(in[Top(x,0)]));
		}
		else {
			if(Col[x]){
				modify(fa[x],max(1,fa[Top(x,1)]),-cb.ask(in[x]),1);
				c.add(in[x],-1),Col[x]=0;
				modify(fa[x],max(1,fa[Top(x,0)]), cw.ask(in[x]),0);
			}
			else {
				modify(fa[x],max(1,fa[Top(x,0)]),-cw.ask(in[x]),0);
				c.add(in[x], 1),Col[x]=1;
				modify(fa[x],max(1,fa[Top(x,1)]), cb.ask(in[x]),1);
			}
		}
	}
	return 0;
}
