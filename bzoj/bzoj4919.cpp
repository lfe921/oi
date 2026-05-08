#include<bits/stdc++.h>
#define mao multiset<int>::iterator
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,a[200005],head[200005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
multiset<int> sett[200005];
void merge(int x,int t){
	if(sett[t].size()>sett[x].size())
		swap(sett[x],sett[t]);
	mao it=sett[t].begin();
	for(;it!=sett[t].end();it++)
		sett[x].insert(*it);
	sett[t].clear();
}
void dfs(int x){
	for(int i=head[x];i;i=e[i].nxt){
		dfs(e[i].t);merge(x,e[i].t);
	}
	mao it=sett[x].lower_bound(a[x]);
	if(it!=sett[x].end())sett[x].erase(it);
	sett[x].insert(a[x]);
}
int main(){
	n=read();
	for(int i=1,u;i<=n;i++)
		a[i]=read(),u=read(),add(u,i);
	dfs(1);
	printf("%d\n", (int)sett[1].size());
	return 0;
}
/*#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cstdio>
#define maxn 200005
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,eot,head[maxn],tot,ans,val[maxn];
struct edge{
	int t,nxt;
}e[maxn];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};
	head[u]=eot;
}
int p[maxn],v[maxn],rt[maxn];
bool cmp(const int &a,const int &b){return val[a]<val[b];}
struct segtree{
	int ls,rs,sum,tag;
}s[maxn<<4];
void pushdown(int x){
	if(s[x].ls)s[s[x].ls].sum+=s[x].sum,s[s[x].ls].tag=max(s[x].tag,s[s[x].ls].tag+s[x].sum);
	if(s[x].rs)s[s[x].rs].sum+=s[x].sum,s[s[x].rs].tag=max(s[x].tag,s[s[x].rs].tag+s[x].sum);
	s[x].sum=0;
}
int merge(int u,int v){
	if(u==0||v==0)return u^v;
	pushdown(u),pushdown(v);
	if(!s[u].ls)s[u].ls=s[v].ls,s[s[u].ls].tag+=s[u].tag,s[s[u].ls].sum+=s[u].tag+s[u].sum;
	else if(!s[v].ls)s[s[u].ls].tag+=s[v].tag,s[s[u].ls].sum+=s[v].tag+s[v].sum;
	else s[u].ls=merge(s[u].ls,s[v].ls);
	if(!s[u].rs)s[u].rs=s[v].rs,s[s[u].rs].tag+=s[u].tag,s[s[u].rs].sum+=s[u].tag+s[u].sum;
	else if(!s[v].rs)s[s[u].rs].tag+=s[v].tag,s[s[u].rs].sum+=s[v].tag+s[v].sum;
	else s[u].rs=merge(s[u].rs,s[v].rs);
	s[u].tag+=s[v].tag;
	return u;
}
void modify(int l,int r,int &id,int ql,int qr,int val){
	if(!id)id=++tot;
	if(ql<=l&&qr>=r){
		s[id].tag=max(s[id].tag,val);
		return;
	}
	pushdown(id);
	int mid=(l+r)>>1;
	if(ql<=mid)modify(l,mid,s[id].ls,ql,qr,val);
	if(qr>mid)modify(mid+1,r,s[id].rs,ql,qr,val);
}
int query(int l,int r,int id,int po){
	if(id==0||po==0)return 0;
	if(l==r)return s[id].tag;
	pushdown(id);
	int mid=(l+r)>>1;
	if(po<=mid)return max(s[id].tag,query(l,mid,s[id].ls,po));
	else return max(s[id].tag,query(mid+1,r,s[id].rs,po));
}
void dfs(int x){
	for(int i=head[x];i;i=e[i].nxt){
		dfs(e[i].t);
		rt[x]=merge(rt[x],rt[e[i].t]);
	}
	modify(1,m,rt[x],v[x],m,query(1,m,rt[x],v[x]-1)+1);
}
void find(int x){
	ans=max(ans,s[x].tag);
	pushdown(x);
	if(s[x].ls)find(s[x].ls);
	if(s[x].rs)find(s[x].rs);
}
int main() {
	n=read();int tmp;
	for(int i=1; i<=n; i++) {
		val[i]=read(),tmp=read(),p[i]=i;
		if(i!=1)add(tmp,i);
	}
	sort(p+1,p+n+1,cmp);
	for(int i=1; i<=n; i++) {
		if(i==1||val[p[i]]>val[p[i-1]])m++;
		v[p[i]]=m;
	}
	dfs(1);
	find(rt[1]);
	printf("%d\n",ans);
	return 0;
}*/
/*int n,m,cnt,tot,ans;
int to[maxn],next[maxn],head[maxn],p[maxn],val[maxn],v[maxn],rt[maxn];
inline void add(int a,int b) {
	to[cnt]=b,next[cnt]=head[a],head[a]=cnt++;
}
bool cmp(const int &a,const int &b) {
	return val[a]<val[b];
}
struct sag {
	int ls,rs,tag,sum;
} s[maxn<<6];
inline void pushdown(int x) {
	if(s[x].ls) s[s[x].ls].sum+=s[x].sum,s[s[x].ls].tag=max(s[s[x].ls].tag+s[x].sum,s[x].tag);
	if(s[x].rs) s[s[x].rs].sum+=s[x].sum,s[s[x].rs].tag=max(s[s[x].rs].tag+s[x].sum,s[x].tag);
	s[x].sum=0;
}
int merge(int a,int b) {
	if(!a||!b)  return a^b;
	pushdown(a),pushdown(b);
	if(!s[a].ls)    s[a].ls=s[b].ls,s[s[a].ls].tag+=s[a].tag,s[s[a].ls].sum+=s[a].tag+s[a].sum;
	else    if(!s[b].ls)    s[s[a].ls].tag+=s[b].tag,s[s[a].ls].sum+=s[b].tag+s[b].sum;
	else    s[a].ls=merge(s[a].ls,s[b].ls);
	if(!s[a].rs)    s[a].rs=s[b].rs,s[s[a].rs].tag+=s[a].tag,s[s[a].rs].sum+=s[a].tag+s[a].sum;
	else    if(!s[b].rs)    s[s[a].rs].tag+=s[b].tag,s[s[a].rs].sum+=s[b].tag+s[b].sum;
	else    s[a].rs=merge(s[a].rs,s[b].rs);
	s[a].tag+=s[b].tag;
	return a;
}
void updata(int l,int r,int &x,int a,int b,int c) {
	if(!x)  x=++tot;
	if(a<=l&&r<=b) {
		s[x].tag=max(s[x].tag,c);
		return ;
	}
	pushdown(x);
	int mid=(l+r)>>1;
	if(a<=mid)   updata(l,mid,s[x].ls,a,b,c);
	if(b>mid)    updata(mid+1,r,s[x].rs,a,b,c);
}
int query(int l,int r,int x,int a) {
	if(!x||!a)  return 0;
	if(l==r)    return s[x].tag;
	pushdown(x);
	int mid=(l+r)>>1;
	if(a<=mid)   return max(s[x].tag,query(l,mid,s[x].ls,a));
	return max(s[x].tag,query(mid+1,r,s[x].rs,a));
}
void dfs(int x) {
	for(int i=head[x]; i!=-1; i=next[i])  dfs(to[i]),rt[x]=merge(rt[x],rt[to[i]]);
	updata(1,m,rt[x],v[x],m,query(1,m,rt[x],v[x]-1)+1);
}
void find(int x) {
	ans=max(ans,s[x].tag);
	pushdown(x);
	if(s[x].ls) find(s[x].ls);
	if(s[x].rs) find(s[x].rs);
}
inline int rd() {
	int ret=0,f=1;
	char gc=getchar();
	while(gc<'0'||gc>'9') {
		if(gc=='-')    f=-f;
		gc=getchar();
	}
	while(gc>='0'&&gc<='9')   ret=ret*10+(gc^'0'),gc=getchar();
	return ret*f;
}
int main() {
	n=rd();
	int i,a;
	memset(head,-1,sizeof(head));
	for(i=1; i<=n; i++) {
		val[i]=rd(),a=rd(),p[i]=i;
		if(i!=1)    add(a,i);
	}
	sort(p+1,p+n+1,cmp);
	for(i=1; i<=n; i++) {
		if(i==1||val[p[i]]>val[p[i-1]])  m++;
		v[p[i]]=m;
	}
	dfs(1),find(rt[1]);
	printf("%d",ans);
	return 0;
}*/
