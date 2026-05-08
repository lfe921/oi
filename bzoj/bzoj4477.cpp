#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,l,head[100005],eot;
struct edge{
	int t,nxt;
	int len;char s[15];
}e[200005];
char S[15];
void add(int u,int v){
	e[++eot].t=v,e[eot].nxt=head[u],head[u]=eot;
	scanf("%s", S+1),e[eot].len=e[eot+1].len=strlen(S+1);
	for(int i=1;i<=e[eot].len;i++)e[eot].s[i]=S[i];
	e[++eot].t=u,e[eot].nxt=head[v],head[v]=eot;
	for(int i=1;i<=e[eot].len;i++)e[eot].s[i]=S[i];
}
int fa[100005][20],dep[100005];
struct trie{
	int siz,ch[26];
}t[1000005];
int sz,root[100005];
void insert(int &id,int pre,edge E,int dep){
	id=++sz;t[id].siz=t[pre].siz+1;if(dep>E.len)return;
	memcpy(t[id].ch,t[pre].ch,sizeof(t[pre].ch));
	insert(t[id].ch[E.s[dep]-'a'],t[pre].ch[E.s[dep]-'a'],E,dep+1);
}
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x][0])continue;
		fa[e[i].t][0]=x;
		insert(root[e[i].t],root[x],e[i],1);
		dfs(e[i].t);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int query(int x){
	x=root[x];
	for(int i=1;i<=l;i++)
		x=t[x].ch[S[i]-'a'];
	return t[x].siz;
}
int main(){
//	freopen("data.in","r",stdin);
	n=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1);
	for(int Q=read(),u,v;Q--;){
		u=read(),v=read(),scanf("%s", S+1),l=strlen(S+1);
		printf("%d\n", query(u)+query(v)-(query(lca(u,v))<<1));
	}
	return 0;
}
