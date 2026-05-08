#include<bits/stdc++.h>
#define N 100010
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[N],eot=0,deg[N];
struct edge {
	int to,next;
} e[N<<1];
inline void add(int x,int y) {
	e[++eot]=(edge){y,head[x]};head[x]=eot;
}
bool vis[N],inq[N],flag;
void dfs(int x) {
	vis[x]=inq[x]=1;
	for(int i=head[x]; i; i=e[i].next) {
		if(inq[e[i].to])flag=1;
		if(!vis[e[i].to])dfs(e[i].to);
		if(flag){inq[x]=0;return;}
	}
	inq[x]=0;
}
vector<int>a[50010];
inline bool check(int mid) {
	memset(head,0,sizeof(head));
	memset(vis,0,sizeof(vis));
	eot=0,flag=0;
	for(int i=1; i<=mid; ++i) {
		for(int j=1; j<(signed)a[i].size(); ++j)
			add(a[i][j-1],a[i][j]);
	}
	for(int i=1; i<=n; ++i) if(!vis[i]) 
		{dfs(i);if(flag) return 0;}
	return 1;
}
int main() {
	n=read(),m=read();int l=1,r=m;
	for(int i=1; i<=m; ++i) {
		int owo=read();
		while(owo--) a[i].push_back(read());
	}
	for(int mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
		(check(mid))?l=mid+1:r=mid-1;
	memset(head,0,sizeof(head));eot=0,l--;
	priority_queue<int,vector<int>,greater<int> > q;
	for(int i=1; i<=l; ++i) {
		for(int j=1; j<(signed)a[i].size(); ++j)
			add(a[i][j-1],a[i][j]),deg[a[i][j]]++;
	}
	for(int i=1; i<=n; ++i)if(!deg[i])q.push(i);
	while(!q.empty()) {
		int x=q.top();q.pop();printf("%d ",x);
		for(int i=head[x]; i; i=e[i].next)
			if(--deg[e[i].to]==0) q.push(e[i].to);
	}
	return 0;
}
/*#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[100005],eot,deg[100005],lim;
struct edge{
	int t,nxt;
}e[200005],a[200005];
int headd[100005],eott;
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
void adde(int u,int v){
	a[++eott]=(edge){v,headd[u]};headd[u]=eott;
}
bool vis[100005],in[100005],flag;
void dfs(int x){
	vis[x]=in[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		if(in[e[i].t])flag=1;
	//	if(in[e[i].t]){flag=1;return;}
		if(!vis[e[i].t])dfs(e[i].t);
		if(flag){in[x]=0;return;}
	}
	in[x]=0;
}
int q[100005],top;
bool check(int x){
	int tmp=read(),las=read(),t;top=0;
//	memset(in,0,sizeof(in));
	q[0]=las;
	memset(vis,0,sizeof(vis));flag=0;
	for(int i=2;i<=tmp;i++)
		t=read(),add(las,t),las=t,q[++top]=t;
	for(int i=1;i<=n;i++)if(!vis[i])
		{dfs(i);if(flag)return 0;}
	for(int i=1;i<=top;i++)adde(q[i-1],q[i]);
	for(int i=1;i<=top;i++)deg[q[i]]++;
	return 1;
}
int main(){
//	freopen("hzwer.in.cpp","r",stdin);
	n=read(),m=read(),lim=m;
	for(int i=1;i<=m;i++){
		if(!check(i)){lim=i-1;}
	}
//	cout<<lim<<endl; 
//	for(int i=1;i<=n;i++)cout<<deg[i]<<" ";cout<<endl;
	for(int i=lim+2,tmp;i<=m;i++){
		tmp=read();while(tmp--)read();
	}
	priority_queue<int,vector<int>,greater<int> > q;
	for(int i=1;i<=n;i++)if(!deg[i])q.push(i);
	while(!q.empty()){
		int x=q.top();q.pop();printf("%d ", x);
		for(int i=headd[x];i;i=a[i].nxt)
			if((--deg[e[i].t])==0)q.push(a[i].t);
	}
	return 0;
}*/
/*
4 3
3 1 2 3
2 4 2
3 3 4 1
*/
