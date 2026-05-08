#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int win[300005],num[300005];
int n,m,head[300005],eot;
ll h[300005];
struct edge{
	int t,nxt;
}e[300005];
int fa[300005],op[300005];ll v[300005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
ll s[300005];int c[300005];
struct node{
	int ls,rs,dis;
	ll mul,add,val;
}t[300005];
int root[300005];
void pushdown(int id){
	if(t[id].mul==1&&!t[id].add)return;
	if(t[id].ls){
		t[t[id].ls].val=t[t[id].ls].val*t[id].mul+t[id].add;
		t[t[id].ls].mul*=t[id].mul,(t[t[id].ls].add*=t[id].mul)+=t[id].add;
	}
	if(t[id].rs){
		t[t[id].rs].val=t[t[id].rs].val*t[id].mul+t[id].add;
		t[t[id].rs].mul*=t[id].mul,(t[t[id].rs].add*=t[id].mul)+=t[id].add;
	}
	t[id].mul=1,t[id].add=0;
}
int merge(int id1,int id2){
	if(!id1||!id2)return id1|id2;
	if(t[id1].val>t[id2].val)id1^=id2^=id1^=id2;
	pushdown(id1);
	t[id1].rs=merge(t[id1].rs,id2);
	if(t[t[id1].rs].dis>t[t[id1].ls].dis)
		t[id1].ls^=t[id1].rs^=t[id1].ls^=t[id1].rs;
	t[id1].dis=t[t[id1].rs].dis+1;
	return id1;
}
int dep[300005];
void dfs(int x){
	dep[x]=dep[fa[x]]+1;
	for(int i=head[x];i;i=e[i].nxt)
		dfs(e[i].t),root[x]=merge(root[x],root[e[i].t]);
	while(root[x]&&t[root[x]].val<h[x]){
		pushdown(root[x]);
		win[root[x]]=dep[c[root[x]]]-dep[x],num[x]++;
		root[x]=merge(t[root[x]].ls,t[root[x]].rs);
	}
	if(op[x])t[root[x]].val*=v[x],t[root[x]].mul*=v[x],t[root[x]].add*=v[x];
	else t[root[x]].val+=v[x],t[root[x]].add+=v[x]; 
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)h[i]=read();
	for(int i=2;i<=n;i++){
		fa[i]=read(),add(fa[i],i);
		op[i]=read(),v[i]=read();
	}
	for(int i=1;i<=m;i++){
		s[i]=read(),c[i]=read();
		t[i].mul=1,t[i].add=0,t[i].val=s[i];
		root[c[i]]=merge(root[c[i]],i);
	}
	dfs(1);
	while(root[1]){
		pushdown(root[1]);
		win[root[1]]=dep[c[root[1]]]-dep[1]+1;
		root[1]=merge(t[root[1]].ls,t[root[1]].rs);
	}
	for(int i=1;i<=n;i++)printf("%d\n", num[i]);
	for(int i=1;i<=m;i++)printf("%d\n", win[i]);
	return 0;
}
