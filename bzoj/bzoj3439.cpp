#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,head[300005],eot,ch[300005][26],sz;
struct edge{
	int t,nxt;
}e[300005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
char ss[300005];
void build(char *s, int id){
	int len=strlen(s),now=0;
	for(int i=len-1;i>=0;i--){
		if(!ch[now][s[i]-'a'])ch[now][s[i]-'a']=++sz;
		now=ch[now][s[i]-'a'];
	}
	add(now,id);
//	cout<<"Edge from "<<sz<<" to "<<id<<endl;
}
int dfn,in[100005],out[100005],q[100005];
void dfs(int x){
	int tmp=dfn;//cout<<"DFS_"<<x<<" "<<tmp<<endl;
	for(int i=head[x];i;i=e[i].nxt)q[++dfn]=e[i].t;
	for(int i=0;i<26;i++)if(ch[x][i])dfs(ch[x][i]);
	for(int i=head[x];i;i=e[i].nxt)in[e[i].t]=tmp,out[e[i].t]=dfn;
}
int root[100005];
struct JZM_tree{
	int ls,rs,val;
}t[2000005];
void build(int &id,int pre,int l,int r,int v){
	t[id=++sz]=t[pre];
	if(l==r){t[id].val++;return;}
	int mid=(l+r)>>1;
	if(mid>=v)build(t[id].ls,t[pre].ls,l,mid,v);
	else build(t[id].rs,t[pre].rs,mid+1,r,v);
	t[id].val=t[t[id].ls].val+t[t[id].rs].val;
}
int query(int L,int R,int l,int r,int v){
//	cout<<"query_"<<L<<" "<<R<<" "<<l<<" "<<r<<" "<<v<<endl;
	if(l==r)return l;int mid=(l+r)>>1;
	if(t[t[R].ls].val-t[t[L].ls].val>=v)return query(t[L].ls,t[R].ls,l,mid,v);
	else return query(t[L].rs,t[R].rs,mid+1,r,v-t[t[R].ls].val+t[t[L].ls].val);
}
int Query(int L,int R,int l,int r,int v){
	if(t[R].val-t[L].val<v)return -1;
	else return query(L,R,l,r,v);
}
int main(){
//	freopen("test.in","r",stdin);
	n=read();
	for(int i=1;i<=n;i++){scanf("%s", ss);build(ss,i);}
//	for(int i=0;i<=sz;i++,cout<<endl)for(int j=0;j<26;j++)cout<<ch[i][j]<<" ";cout<<endl;
	dfs(0),sz=0;
	for(int i=1;i<=n;i++)build(root[i],root[i-1],1,n,q[i]);
//	for(int i=1;i<=sz;i++)cout<<t[i].ls<<" "<<t[i].rs<<" "<<t[i].val<<endl;cout<<endl;
//	for(int i=1;i<=n;i++)cout<<q[i]<<" "<<in[q[i]]<<" "<<out[q[i]]<<endl;cout<<endl;
//	for(int i=1;i<=n;i++)cout<<root[i]<<" ";cout<<endl;
	for(int i=1,x;i<=n;i++){
		x=read(),printf("%d\n", Query(root[in[i]],root[out[i]],1,n,x));
	}
	return 0;
}
