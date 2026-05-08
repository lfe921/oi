/*
1° 主席树. 
枚举每一个忍者当管理者，由于选忍者的顺序满足薪水单调不减，可以用dfs序+主席树维护出子树中权值之和小于等于k最多有多少个. 
维护的时候需要维护sum权值和以及s满足条件的忍者的个数。注意建的是权值线段树. 
2° 可并堆. 
3°splay+启发式合并. 
*/
//主席树. 
#include<bits/stdc++.h>
#define ll long long
#define _ 100005
#define __ 200005
#define ___ 2000005
using namespace std;
inline ll read(){
	ll x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,a[_],eot,head[_],p[_],sz;
struct edge{
	int t,nxt;
}e[__];
int num_[_],num[_];
ll ans,ANS,k,kk,realans,power[_];
bool cmp(int x,int y){return a[x]<a[y];}
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};
	head[u]=eot;
}
int in[_],dfs_clock,out[_],val[_],root[_];
void dfs(int x){
	in[x]=++dfs_clock;
	val[dfs_clock]=a[x],num[dfs_clock]=num_[x];
	for(int i=head[x];i;i=e[i].nxt)dfs(e[i].t);
	out[x]=dfs_clock;
}
struct JZM_tree{
	int ls,rs;
	ll sum,s;
}t[___];
void build(int &id,int l,int r,int pos,int vall){
	t[++sz].sum=t[id].sum+(ll)vall,t[sz].s=t[id].s+1;
	t[sz].ls=t[id].ls,t[sz].rs=t[id].rs,id=sz;
	if(l==r)return;int mid=(l+r)>>1;
	if(pos<=mid)build(t[id].ls,l,mid,pos,vall);
	else build(t[id].rs,mid+1,r,pos,vall);
}
int query(int l,int r,int ql,int qr,ll vall){
	if(l==r)return ans+(((t[qr].sum-t[ql].sum!=0)&&(ANS+t[qr].sum-t[ql].sum<=kk)));
	int mid=(l+r)>>1;ll tmp=t[t[qr].ls].sum-t[t[ql].ls].sum;
	if(tmp>=vall)return query(l,mid,t[ql].ls,t[qr].ls,vall);
	else{
		ans+=t[t[qr].ls].s-t[t[ql].ls].s;ANS+=tmp;
		return query(mid+1,r,t[ql].rs,t[qr].rs,vall-tmp);
	}
}
int main(){
	n=read(),k=read(),kk=k;int ttt;
	for(int i=1;i<=n;i++){
		ttt=read(),p[i]=i;if(ttt)add(ttt,i);
		a[i]=read(),power[i]=read();
	}
	sort(p+1,p+1+n,cmp);
	for(int i=1;i<=n;i++)num_[p[i]]=i;
	dfs(1);
	root[0]=sz=0;
	for(int i=1;i<=n;i++){
		root[i]=root[i-1];
		build(root[i],1,n,num[i],val[i]);
	}
	for(int i=1;i<=n;i++){
		int l=in[i]-1,r=out[i];ans=ANS=0;
		ll cnt=query(1,n,root[l],root[r],k);
		realans=max(realans,power[i]*cnt);
	}
	printf("%lld\n", realans);return 0;
}
/*
5 4
0 3 3
1 3 5
2 2 2
1 2 4
2 3 1
*/
/*可并堆.  
#include<iostream>
#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<set>
#include<ctime>
#include<vector>
#include<queue>
#include<algorithm>
#include<map>
#define inf 1000000000
#define ll long long 
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
ll ans;
int n,m,cnt,tot;
int last[100005];
int C[100005],L[100005],root[100005];
ll sum[100005],size[100005];
struct edge{
	int to,next;
}e[100005];
void insert(int u,int v){
	e[++cnt].to=v;e[cnt].next=last[u];last[u]=cnt;
}
struct Ltree{
	int v[100005];
	int l[100005],r[100005];
	int merge(int x,int y){
		if(x==0||y==0)return x+y;
		if(v[x]<v[y])swap(x,y);
		r[x]=merge(r[x],y);
		swap(l[x],r[x]);
		return x;
	}
	void pop(int &x){
		x=merge(l[x],r[x]);
	}
	int top(int x){
		return v[x];
	}
}heap;
void dfs(int x){
	root[x]=++tot;heap.v[tot]=C[x];
	size[x]=1;
	sum[x]=C[x];
	for(int i=last[x];i;i=e[i].next){
		dfs(e[i].to);
		sum[x]+=sum[e[i].to];
		size[x]+=size[e[i].to];
		root[x]=heap.merge(root[x],root[e[i].to]);
	}
	while(sum[x]>m){
		sum[x]-=heap.top(root[x]);heap.pop(root[x]);
		size[x]--;
	}
	ans=max(ans,size[x]*L[x]);
}
int main(){
	n=read();m=read();
	for(int i=1;i<=n;i++){
		int x=read();
		insert(x,i);
		C[i]=read();L[i]=read();
	}
	dfs(1);
	printf("%lld",ans);
	return 0;
}
*/
