#include<bits/stdc++.h>
using namespace std;
inline void read(int &x) {
	x=0;char ch=getchar();for(;ch<48||ch>57;ch=getchar());
	for(;ch>47&&ch<58;ch=getchar())x=(x<<1)+(x<<3)+ch-'0';
}
int n,m,Q,mp[35][35];
int dis[35][35],hd,tl;
int head[3605],eot;
struct edge{
	int t,nxt,w;
}e[28805];
void add(int u,int v,int w){
	e[++eot]=(edge){v,head[u],w};head[u]=eot;
}
pair<int,int> q[905];
#define X first
#define Y second
#define tx x.X+dx[d]
#define ty x.Y+dy[d]
#define MP make_pair
const int dx[]={-1,1,0,0};
const int dy[]={0,0,-1,1};
int id(int x,int y,int d){return (x-1)*120+(y-1)*4+d;}
inline bool ok(int x,int y){return mp[x][y]&&!dis[x][y];}
void bfs(int kx,int ky,int Tx,int Ty,int dir){//空格，目标，方向 
	memset(dis,0,sizeof(dis));
	hd=tl=0,q[++tl]=MP(kx,ky),dis[kx][ky]=1;
	for(pair<int,int> x;hd<tl;){
		x=q[++hd];
		for(int d=0;d<4;d++)if(ok(tx,ty)&&!(tx==Tx&&ty==Ty))
			dis[tx][ty]=dis[x.X][x.Y]+1,q[++tl]=MP(tx,ty);
	}
	if(dir){
		pair<int,int>x=MP(Tx,Ty);for(int d=0;d<4;d++)
			if(dis[tx][ty]&&!(tx==kx&&ty==ky))
				add(id(Tx,Ty,dir),id(Tx,Ty,d+1),dis[tx][ty]-1);
		add(id(Tx,Ty,dir),id(kx,ky,dir==1?2:dir==2?1:dir==3?4:3),1);
	}
}
int D[3605];
#define pii pair<int,int> 
priority_queue<pii,vector<pii>,greater<pii> > _q;
void DIJ(int sx,int sy){
	memset(D,0x3f,sizeof(D));pii x=MP(sx,sy);
	for(int d=0;d<4;d++)if(dis[tx][ty])
		D[id(sx,sy,d+1)]=dis[tx][ty]-1,_q.push(MP(dis[tx][ty]-1,id(sx,sy,d+1)));
	for(;!_q.empty();){
		x=_q.top(),_q.pop();if(x.first!=D[x.Y])continue;
		for(int i=head[x.Y];i;i=e[i].nxt)if(D[e[i].t]>D[x.Y]+e[i].w)
			{D[e[i].t]=D[x.Y]+e[i].w;_q.push(MP(D[e[i].t],e[i].t));}
	}
}
#undef tx
#undef ty
int main(){
	read(n),read(m),read(Q);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)read(mp[i][j]);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)if(mp[i][j]){
			if(mp[i-1][j])bfs(i-1,j,i,j,1);
			if(mp[i+1][j])bfs(i+1,j,i,j,2);
			if(mp[i][j-1])bfs(i,j-1,i,j,3);
			if(mp[i][j+1])bfs(i,j+1,i,j,4);
		}
	for(int kx,ky,sx,sy,tx,ty,ans;Q--;){
		read(kx),read(ky),read(sx),read(sy),read(tx),read(ty);
		if(sx==tx&&sy==ty){puts("0");continue;}
		bfs(kx,ky,sx,sy,0),DIJ(sx,sy);ans=0x3f3f3f3f;
		for(int d=0;d<4;d++)ans=min(ans,D[id(tx,ty,d+1)]);
		printf("%d\n", ans<0x3f3f3f3f?ans:-1);
	}
	return 0;
}
