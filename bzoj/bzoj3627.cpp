#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,lim,eot,head[10005];double cost;
struct edge{
	int t,nxt;double w;
}e[40005];
void add(int u,int v,double w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
}
string s;map<string,int> mp; 
int st,ed;bool gas[10005],lit[10005];
double light[10005],ans=1e9;
double d[10005][15];bool vis[10005][15];
struct node{
	int po,_k;
	node(int a=0,int c=0):po(a),_k(c) {}
	bool operator < (const node &B) const {return d[po][_k]>d[B.po][B._k];}
};
struct Edge{
	int t,nxt;
	double w,light_;
}a[40005];
int Head[10005],Eot;
void Add(int u,int v,double w,double l){
	a[++Eot]=(Edge){v,Head[u],w,l};Head[u]=Eot;
}
void preDJ(int stt){
	priority_queue<node> q;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=k;j++)d[i][j]=1e9;
//	memset(d,0x3f,sizeof(d));
	memset(vis,0,sizeof(vis));
	d[stt][0]=0;
	q.push(node(stt,0));
	while(!q.empty()){
		node x=q.top();q.pop();vis[x.po][x._k]=0;
		for(int i=head[x.po];i;i=e[i].nxt){
			int tmp=x._k+lit[e[i].t];
			if(tmp<=k&&d[x.po][x._k]+e[i].w<d[e[i].t][tmp]&&d[x.po][x._k]+e[i].w<=lim)
			{
				d[e[i].t][tmp]=d[x.po][x._k]+e[i].w;
				if(!vis[e[i].t][tmp]){vis[e[i].t][tmp]=1;q.push(node(e[i].t,tmp));}
			}
		}
	}
	for(int i=0;i<=k;i++)
		for(int j=1;j<=n;j++)if(gas[j]){
			if(j!=stt&&d[j][i]<=lim)Add(stt,j,d[j][i]+cost,i);
		}
}
void DJ(){
	priority_queue<node> q;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=k;j++)d[i][j]=1e9;
//	memset(d,0x3f,sizeof(d));
	memset(vis,0,sizeof(vis));
	d[st][0]=0;
	q.push(node(st,0));
	while(!q.empty()){
		node x=q.top();q.pop();vis[x.po][x._k]=0;
		for(int i=Head[x.po];i;i=a[i].nxt){
			int tmp=x._k+a[i].light_;
			if(tmp<=k&&d[x.po][x._k]+a[i].w<d[a[i].t][tmp])
			{
				d[a[i].t][tmp]=d[x.po][x._k]+a[i].w;
				if(!vis[a[i].t][tmp]){vis[a[i].t][tmp]=1;q.push(node(a[i].t,tmp));}
			}
		}
	}
	for(int i=0;i<=k;i++)ans=min(ans,(double)d[ed][i]);
	printf("%.3lf\n", (double)ans-cost);//减掉起点、终点多算的一遍. 
}
int main(){
	n=read(),m=read(),k=read(),lim=read(),cost=read();
	for(int i=1;i<=n;i++){
		cin>>s;mp[s]=i;double aa=read(),bb=read();
		if(aa)lit[i]=1,light[i]=(double)(aa*aa)/(double)(2.0*(aa+bb));
		if(s.find("start")!=string::npos)st=i,gas[i]=1;
		if(s.find("end")!=string::npos)ed=i,gas[i]=1;
		if(s.find("gas")!=string::npos)gas[i]=1;
	}
//	for(int i=1;i<=n;i++)cout<<light[i]<<" ";cout<<endl;
	for(int i=1,u,v,w;i<=m;i++){
		cin>>s;u=mp[s];cin>>s;v=mp[s];cin>>s;w=read();
		add(u,v,(double)w+light[v]),add(v,u,(double)w+light[u]);
	}
	for(int i=1;i<=n;i++)if(gas[i])preDJ(i);
	DJ();return 0;
}
/*
5 8 1 100 10
start 0 0
azhan 10 10
xxgasxx 0 5
bpoint 20 5
end 0 100
start azhan sdf 30
azhan xxgasxx ewfg 20
start end r3tg 200
end azhan 1xq2 70
azhan bpoint gg 10
xxgasxx bpoint kk 30
bpoint end dsg 40
xxgasxx end t_s 100
*/
