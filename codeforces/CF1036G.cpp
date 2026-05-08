#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline int min(const int &x,const int &y) {return x<y?x:y;}
inline int max(const int &x,const int &y) {return x>y?x:y;}
inline bool updmn(int &x,const int &y){return x<y?1:x=y,0;}
inline bool updmx(int &x,const int &y){return x>y?1:x=y,0;}
int n,m,head[1000005],eot,in[1000005],out[1000005],num;
struct edge{
	int t,nxt;
}e[2000005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};
	head[u]=eot,out[u]++,in[v]++;
}
bool vis[20][1000005];
void dfs(int x,int id){
	vis[id][x]=1;for(int i=head[x];i;i=e[i].nxt)
		if(!vis[id][e[i].t])dfs(e[i].t,id);
}
int to[25],top;bool use[20];
int main(){
	n=read(),m=read();
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),add(u,v);
	for(int i=1;i<=n;i++){
		if(!in[i])dfs(i,num++);
		if(!out[i])to[top++]=i;
	}
	for(int i=1,ans=0,t=0;i<(1<<num)-1;ans=t=0,i++){
		for(int j=0;j<num;j++)if(i&(1<<j)){
			t++;for(int p=0;p<top;p++)
				if(vis[j][to[p]]&&!use[p])use[p]=1,ans++;
		}
		if(ans<=t)return puts("NO"),0;
		for(int p=0;p<top;p++)use[p]=0;
	}
	puts("YES");
	return 0;
}
