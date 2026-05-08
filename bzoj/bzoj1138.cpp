//https://blog.csdn.net/popoqqq/article/details/45848291
#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void print(int x)
	{if(x>9)print(x/10);putchar(x%10+'0');}
int n,m,head[405][26],Head[405][26],eot;
struct edge{
	int t,nxt;
}e[120005];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u][w]};head[u][w]=eot;
	e[++eot]=(edge){u,Head[v][w]};Head[v][w]=eot;
}
int f[405][405],g[405][405][26];
#include<queue>
#define MP make_pair
queue<pair<int,pair<int,int> > > q;
pair<int,pair<int,int> > tmp;
void bfs(){
	for(int i=1;i<=n;i++)
		f[i][i]=0,q.push(MP(i,MP(i,-1)));
	for(int i=1;i<=n;i++)for(int j=0;j<26;j++)
		g[i][i][j]=0,q.push(MP(i,MP(i,j)));
	for(int u,v,w;!q.empty();){
		tmp=q.front(),q.pop(),u=tmp.first;
		v=tmp.second.first,w=tmp.second.second;
		if(~w){
			for(int i=Head[u][w];i;i=e[i].nxt){
				if(g[u][v][w]+1<f[e[i].t][v]){
					f[e[i].t][v]=g[u][v][w]+1;
					q.push(MP(e[i].t,MP(v,-1)));
				}
			}
		}
		else {
			for(int j=0;j<26;j++){
				for(int i=head[v][j];i;i=e[i].nxt){
					if(f[u][v]+1<g[u][e[i].t][j]){
						g[u][e[i].t][j]=f[u][v]+1;
						q.push(MP(u,MP(e[i].t,j)));
					}
				}
			}
		}
	}
}
int main(){
	n=read(),m=read();char ss[2];
	for(int i=1,u,v;i<=m;i++){
		u=read(),v=read(),scanf("%s", ss);
		add(u,v,ss[0]-'a');
	}
	memset(f,0x3f,sizeof(f));
	memset(g,0x3f,sizeof(g));
	bfs();
	for(int Q=read()-1,x=read(),y;Q--;x=y){
		y=read(),printf("%d\n", f[x][y]==f[0][0]?-1:f[x][y]);
	}
	return 0;
}
