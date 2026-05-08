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
#define inf INT_MAX
using namespace std;
fastread
//m -> 2~9  n -> 1~60  T -> 1~1000
int m,n,tim[65][10],edgenum=1,head[1005];
struct edge{
	int f,t,nxt,liu,cost;
}e[100005];
void add(int u,int v,int liu,int cost){
	e[++edgenum]=(edge){u,v,head[u],liu,cost};
	head[u]=edgenum;
}
void insert(int u,int v,int w,int c)
{add(u,v,w,c);add(v,u,0,-c);}
int dis[1005],fromedge[1005];
bool in[1005];
bool spfa(){
	queue<int> q;
	rep(i,0,1001)dis[i]=inf;
	dis[0]=0,in[0]=1,q.push(0);
	while(!q.empty()){
		int fr=q.front();q.pop();
		for(int i=head[fr];i;i=e[i].nxt){
			if(e[i].liu&&dis[e[i].t]>dis[fr]+e[i].cost){
				dis[e[i].t]=dis[fr]+e[i].cost;
				fromedge[e[i].t]=i;
				if(!in[e[i].t]){
					q.push(e[i].t),in[e[i].t]=1;
				}
			}
		}
		in[fr]=0;
	}
	return dis[1001]!=inf;
}
int ans;
void solve(){
	int tmp=inf;
	for(int i=fromedge[1001];i;i=fromedge[e[i].f])
		tmp=min(tmp,e[i].liu);
	for(int i=fromedge[1001];i;i=fromedge[e[i].f]){
		e[i].liu-=tmp;
		e[i^1].liu+=tmp;
		ans+=e[i].cost*tmp;
	}
}
void fyl(){while(spfa())solve();}
int main(){
	rd(m),rd(n);
	rep(i,1,n)rep(j,1,m)rd(tim[i][j]);
	rep(i,1,n*m){
		add(0,i,1,0),add(i,0,0,0);
	}
	rep(i,n*m+1,n*m+n){
		add(i,1001,1,0),add(1001,i,0,0);
	}
	rep(i,1,m)rep(j,1,n)rep(k,1,n){
		add((i-1)*n+j,n*m+k,1,tim[k][i]*j);//第i个人维修的倒数第j辆是k 
		add(n*m+k,(i-1)*n+j,0,-tim[k][i]*j);
	}
	fyl();
	printf("%.2lf\n", (double)ans/n);
	return 0;
}
