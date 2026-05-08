#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define inf 0x3f3f3f3f
using namespace std;
fastread
int s1,s2,t1,t2,n,m,dis[4][1505],edge[1505][1505],head[1505],tot;
bool in[1505];
queue<int> q;
void spfa(int x,int st){
	memset(dis[st],0x3f,sizeof(dis));
	dis[st][x]=0;
	q.push(x),in[x]=1;
	while(!q.empty()){
		int fr=q.front();q.pop();in[fr]=0;
		rep(i,1,n)if(edge[fr][i]<inf){
			if(dis[st][i]>dis[st][fr]+edge[fr][i]){
				dis[st][i]=dis[st][fr]+edge[fr][i];
				if(!in[i])q.push(i),in[i]=1;
			}
		} 
	}
}
struct Edge{
	int t,nxt,dis;
}e[4500000];
void add(int u,int v,int w){
	e[++tot]=(Edge){v,head[u],w};
	head[u]=tot;
}
int d[1505],f[1505],ans;
void solve(){
	rep(i,1,n)if(!d[i])q.push(i);
	while(!q.empty()){
		int fr=q.front();q.pop();
		ans=max(ans,f[fr]);
		for(int i=head[fr];i;i=e[i].nxt){
			f[e[i].t]=max(f[e[i].t],f[fr]+e[i].dis);
			d[e[i].t]--;
			if(!d[e[i].t])q.push(e[i].t);
		}
	}
}
int main(){
	rd(n),rd(m),rd(s1),rd(t1),rd(s2),rd(t2);
	memset(edge,0x3f,sizeof(edge));
	rep(i,1,n)edge[i][i]=0;
	rep(i,1,m){
		int rd(u),rd(v),rd(w);
		edge[u][v]=edge[v][u]=w;
	}
	spfa(s1,0),spfa(t1,1),spfa(s2,2),spfa(t2,3);
	rep(i,1,n)rep(j,1,n)if(i!=j){
		if(dis[0][i]+edge[i][j]+dis[1][j]==dis[0][t1])
			if(dis[2][i]+edge[i][j]+dis[3][j]==dis[2][t2])
				add(i,j,edge[i][j]),d[j]++;
	}
	rep(i,1,n)if(!d[i])q.push(i);
	solve();
	memset(f,0,sizeof(f));
	memset(head,0,sizeof(head)),tot=0;
	rep(i,1,n)rep(j,1,n)if(i!=j){
		if(dis[0][i]+edge[i][j]+dis[1][j]==dis[0][t1])
			if(dis[3][i]+edge[i][j]+dis[2][j]==dis[2][t2])
				add(i,j,edge[i][j]),d[j]++;
	}
	solve();
	printf("%d\n", ans);
	return 0;
}
/*
9 10
1 6 7 8
1 2 1
2 5 2
2 3 3
3 4 2
3 9 5
4 5 3
4 6 4
4 7 2
5 8 1
7 9 1
*/
