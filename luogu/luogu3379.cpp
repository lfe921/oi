#include<bits/stdc++.h>
#define N 500005
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,m,fr,to,root,tot,dep[N],head[N*2],fa[N][20];
struct edge{
	int t,nxt;
}e[N*2];
void add(int f,int t){
	e[++tot]=(edge){t,head[f]};
	head[f]=tot;
}
void dfs(int x,int pa){
	dep[x]=dep[pa]+1;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t!=pa){
			fa[e[i].t][0]=x;
			dfs(e[i].t,x);
		}
	}
}
void init(){
	for(int i=1;i<=17;i++)
		for(int j=1;j<=n;j++)
			fa[j][i]=fa[fa[j][i-1]][i-1];
}
int lca(int a,int b){
	if(dep[a]<dep[b])swap(a,b);
	for(int i=17;i>=0;i--)
		if(dep[fa[a][i]]>=dep[b])a=fa[a][i];
	if(a==b)return a;
	for(int i=17;i>=0;i--)
		if(fa[a][i]!=fa[b][i])
			a=fa[a][i],b=fa[b][i];
	return fa[a][0];
}
int main(){
	n=read(),m=read(),root=read();
	for(int i=1;i<=n-1;i++){
		fr=read(),to=read();
		add(fr,to),add(to,fr);
	}
	dfs(root,0);init();
	for(int i=1;i<=m;i++){
		fr=read(),to=read();
		printf("%d\n", lca(fr,to));
	}
	return 0;
}
