#include<bits/stdc++.h>
#define swp(a,b) a^=b^=a^=b
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot,ans;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot; 
}
namespace TRIE{
	struct trie{
		int ls,rs,sz,tag;
		void clear(){ls=rs=sz=tag=0;}
	}t[2000005];
	int siz,root[100005];
	#define lson t[id].ls
	#define rson t[id].rs
	void pushdown(int id,int dep){
		if(t[id].tag){
			if(t[id].tag&(1<<(dep-1)))swp(lson,rson);
			t[lson].tag^=t[id].tag,t[rson].tag^=t[id].tag,t[id].tag=0;
		}
	}
	void ins(int &id,int v,int dep){
		t[id=++siz].sz=1;if(!dep)return;
		if(v&(1<<(dep-1)))ins(rson,v,dep-1);
		else ins(lson,v,dep-1);
	}
	int merge(int id1,int id2,int dep){
		if(!id1 || !id2)return id1+id2;
		pushdown(id1,dep),pushdown(id2,dep);
		t[id1].ls=merge(t[id1].ls,t[id2].ls,dep-1);
		t[id1].rs=merge(t[id1].rs,t[id2].rs,dep-1);
		t[id1].sz=t[t[id1].ls].sz+t[t[id1].rs].sz+(dep?0:1);
	//	cout<<"__merge_"<<id1<<" "<<id2<<" "<<t[id1].sz<<endl;
		return id1;
	}
}
using namespace TRIE;
int sg[100005];
bool vis[100005];
void get_Mex(int x){
	for(int id=root[x],dep=19;dep;dep--){
		pushdown(id,dep);
		if(t[t[id].ls].sz<(1<<(dep-1)))id=t[id].ls;
		else sg[x]|=(1<<(dep-1)),id=t[id].rs;
	}
}
void dfs(int x,int pa){
	vis[x]=1;int sum=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		dfs(e[i].t,x);sum^=sg[e[i].t];
	}
	ins(root[x],sum,19);
//	for(int i=1;i<=siz;i++)cout<<t[root[x]].sz<<" ";cout<<endl;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		t[root[e[i].t]].tag=(sum^sg[e[i].t]);
		root[x]=merge(root[x],root[e[i].t],19);
	//	cout<<"	->"<<root[x]<<" "<<t[root[x]].sz<<" "<<t[root[x]].tag<<endl;
	}
	get_Mex(x);
//	cout<<"dfs_"<<x<<" "<<sg[x]<<endl;
}
void solve(){
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),add(u,v);
	for(int i=1;i<=n;i++)
		if(!vis[i])dfs(i,0),ans^=sg[i];//,cout<<"	"<<i<<" "<<sg[i]<<endl;
	puts(ans?"Alice":"Bob");
}
void reset(int T){
	if(!T)return;
	for(int i=1;i<=n;i++)head[i]=sg[i]=root[i]=vis[i]=0;
	for(int i=1;i<=siz;i++)t[i].clear();siz=eot=ans=0;
}
int main(){
	for(int T=read();T--;reset(T))
		n=read(),m=read(),solve();
	return 0;
}
