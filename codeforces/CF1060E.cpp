#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,head[200005],eot;
struct edge{
	int f,t,nxt;
}e[400005];
void add(int u,int v){
	e[++eot]=(edge){u,v,head[u]};head[u]=eot;
	e[++eot]=(edge){v,u,head[v]};head[v]=eot;
}
int cnt1,cnt2;
long long ans;
int dfs(int x,int pa,int col){
	col?cnt1++:cnt2++;int siz=1;
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=pa)siz+=dfs(e[i].t,x,col^1);
	ans+=1LL*siz*(n-siz);return siz;
}
int main(){
	n=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1,0,0);
	printf("%lld\n", (ans+1LL*cnt1*cnt2)>>1LL);
	return 0;
}
