#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,fa[200005],ans;bool circle[200005];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);} 
struct edge{
	int u,v,w;
	inline bool operator < (const edge &B) const {return w>B.w;}
}e[200005];
#define U fa[e[i].u]
#define V fa[e[i].v]
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++)
		e[i].u=read(),e[i].v=read(),e[i].w=read();
	sort(e+1,e+1+m);
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=1;i<=m;i++){
		if(find(e[i].u)!=find(e[i].v)){
			if(circle[U]!=1||circle[V]!=1)
				ans+=e[i].w,circle[V]|=circle[U],fa[U]=V;
		}
		else if(circle[U]==0)ans+=e[i].w,circle[U]=1;
	}
	printf("%d\n", ans);
	return 0;
}
