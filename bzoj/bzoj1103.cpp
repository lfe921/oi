#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,head[250005],eot;
struct edge{
	int t,nxt;
}e[500005];
int in[250005],out[250005],dfs_clock;
void dfs(int x){
	in[x]=++dfs_clock;
	for(int i=head[x];i;i=e[i].nxt)dfs(e[i].t);
	out[x]=dfs_clock;
}
int c[250005];
void mdf(int x,int v){
	for(int i=x;i<=n;i+=(i&(-i)))c[i]+=v;
}
int ask(int x){
	int ret=0;for(;x;x-=(x&-x))ret+=c[x];return ret;
}
int main(){
	n=read();
	for(int i=1,u,v;i<n;i++){
		u=read(),v=read();
		e[++eot]=(edge){v,head[u]},head[u]=eot;
	}
	dfs(1);
	for(int i=2;i<=n;i++)
		mdf(in[i],1),mdf(out[i]+1,-1);
	m=read()+n-1;int a,b;char ss[10];
	while(m--){
		scanf("%s", ss);
		if(ss[0]=='A'){
			a=read(),b=read();
			mdf(in[b],-1),mdf(out[b]+1,1);
		}
		else a=read(),printf("%d\n", ask(in[a]));
	}
	return 0;
}
