#include<bits/stdc++.h>
#define _ 2000005
#define __ 2000005
#define inf 2147483647
using namespace std;
inline int read() {
	int x=0,f=1;char ch=getchar();
	for(; ch<'0'||ch>'9'; ch=getchar())if(ch=='-')f=-1;
	for(; ch>='0'&&ch<='9'; ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,eot,head[_];
struct edge{
	int t,nxt,w;
}e[__];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};
	head[u]=eot;
}
int vis[_],u,v,w;bool in[_];
long long dis[_],ans;
queue<int> q;
int main(){
	n=read(),m=read();
	for(int i=n;i>=1;i--)add(0,i,1);
	for(int i=1;i<=m;i++){
		w=read(),u=read(),v=read();
		if(w==1)add(u,v,0),add(v,u,0);
		else if(w==2){
			add(u,v,1);
			if(u==v)return puts("-1"),0;		
		}
		else if(w==3)add(v,u,0);
		else if(w==4){
			add(v,u,1);
			if(u==v)return puts("-1"),0;
		}
		else if(w==5)add(u,v,0);
	}
	for(int i=1;i<=n;i++)dis[i]=-inf;
	dis[0]=0,vis[0]=in[0]=1;q.push(0);
	while(!q.empty()){
		int x=q.front();q.pop();
		in[x]=0;
		for(int i=head[x];i;i=e[i].nxt){
			if(dis[e[i].t]<dis[x]+e[i].w){
				dis[e[i].t]=dis[x]+(long long)e[i].w;
				if(!in[e[i].t]){
					in[e[i].t]=1,vis[e[i].t]++;
					q.push(e[i].t);
					if(vis[e[i].t]>n)return puts("-1"),0;
				}
			}
		}
	}
	for(int i=1;i<=n;i++)ans+=dis[i];
	printf("%lld\n", ans);
	return 0;
}
