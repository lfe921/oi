#include<cstdio>
#include<iostream>
#include<cmath>
#include<algorithm>
#include<cstring>
#include<vector>
#include<set>
#include<cstdlib>
#include<queue>
using namespace std;
int n,m;
int cl=0;//颜色总数
struct E {
	int v,next;
};
E edge[500001];//点之间边
E Edge[500001];//联通块之间的边
int cash[500001];//每个点能抢到的钱
int bar[500001];//酒吧所在的位置
int color[500001];//color[i]表示点i的颜色
int tarcash[500001];//每个联通块能抢的钱
vector<int> ccom[500001]; //ccom[i]表示颜色为i的点有哪些
int dfn[500001];
int dfnn;//标记dfn的
int low[500001],stack[600001];
int head=0;//stack栈顶
int dis[500001];//SPFA中的dis
bool vis[500001];//SPFA中的vis
int sum=0;
int fir[500001];//head
void add(int u,int v) { //增加点之间的边
	edge[++sum].next=fir[u];
	fir[u]=sum;
	edge[sum].v=v;
}
int Fir[500001],Sum=0;
void Add(int u,int v) { //增加联通块之间的边
	Edge[++Sum].next=Fir[u];
	Fir[u]=Sum;
	Edge[Sum].v=v;
}
int s,p;
void tarjan(int x) {
	stack[++head]=x;
	vis[x]=1;
	dfn[x]=++dfnn;
	low[x]=dfnn;
	for(int i=fir[x]; i; i=edge[i].next) {
		int t=edge[i].v;
		if(!dfn[t]) {
			tarjan(t);
			low[x]=min(low[x],low[t]);
		} else if(vis[t])low[x]=min(low[x],dfn[t]);
	}
	if(dfn[x]==low[x]) {
		color[x]=++cl;//染色
		vis[x]=0;
		ccom[cl].push_back(x);
		while(stack[head]!=x) {
			color[stack[head]]=cl;//染色
			vis[stack[head]]=0;
			ccom[cl].push_back(stack[head]);//颜色为cl的点又增加一个
			head--;
		}
		head--;
	}
}
int main() {
	cin>>n>>m;
	int x,y;
	memset(dfn,0,sizeof(dfn));
	for(int i=1; i<=m; i++) {
		scanf("%d%d",&x,&y);
		add(x,y);
	}
	for(int i=1; i<=n; i++)
		scanf("%d",&cash[i]);
	cin>>s>>p;
	for(int i=1; i<=p; i++)
		scanf("%d",&bar[i]);
	for(int i=1; i<=n; i++) {
		if(dfn[i]==0)tarjan(i);
	}
	for(int i=1; i<=cl; i++){
		for(int j=0; j<ccom[i].size(); j++) {
			tarcash[i]+=cash[ccom[i][j]];//每个联通块能抢到的钱等于它里面每个点的cash[]之和
		}
	}
	for(int i=1; i<=n; i++) {
		for(int j=fir[i]; j; j=edge[j].next) { //枚举边
			if(color[i]!=color[edge[j].v])
				Add(color[i],color[edge[j].v]);
		}
	}
	//SPFA开始
	memset(vis,0,sizeof(vis));
	dis[color[s]]=tarcash[color[s]];
	queue<int> q;
	q.push(color[s]);//将起点s所在的联通块加入SPFA的队列
	vis[color[s]]=1;
	while(!q.empty()) {
		int u=q.front();
		q.pop();
		vis[u]=0;
		for(int i=Fir[u]; i; i=Edge[i].next) {
			int v=Edge[i].v;
			if(dis[v]<dis[u]+tarcash[v]) {
				dis[v]=dis[u]+tarcash[v];
				if(vis[v]==0)
					q.push(v);
			}
		}
	}
	//SPFA结束
	int ans=0;
	for(int i=1; i<=p; i++) {ans=max(ans,dis[color[bar[i]]]);}
	printf("%d\n", ans);
	return 0;
}
//dxyopp110trenton
