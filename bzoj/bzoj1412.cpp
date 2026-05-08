#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define fed(i,x) for(int i=head[x];i!=-1;i=e[i].nxt)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define fin(x) freopen(x".in","r",stdin)
#define fout(x) freopen(x".out","w",stdout)
#define inf 0x3f3f3f3f
#define maxn 10005
using namespace std;
fastread
void print(int x){
    if(x>=10)print(x/10);
    putchar(x%10+'0');
}
int d[maxn],st,ed,tot=-1,head[maxn];
struct edge{
    int t,nxt,val,mx;
}e[maxn*20];
void add(int u,int v,int w,int mx){
    e[++tot]=(edge){v,head[u],w,mx};
    head[u]=tot;
}
void ins(int u,int v,int w){
	add(u,v,0,w);add(v,u,0,0);
}
bool bfs(){
    memset(d,-1,sizeof(d));
    queue<int> q;
    q.push(st);
    d[st]=1;
    while(!q.empty()){
        int fr=q.front();
        q.pop();
        fed(i,fr)if(e[i].mx>e[i].val&&d[e[i].t]==-1){
            d[e[i].t]=d[fr]+1;
            q.push(e[i].t);
        }
    }
    return d[ed]!=-1;
}
int dfs(int u,int v,int w){
    if(u==v)return w;
    int ret=0;
    fed(i,u)if(e[i].mx>e[i].val&&ret<w&&d[e[i].t]==d[u]+1){
        int f=dfs(e[i].t,v,min(w-ret,e[i].mx-e[i].val));
        ret+=f;
        e[i].val+=f;
        e[i^1].val-=f;
    }
    if(!ret)d[u]=-2;
    return ret;
}
int dinic(){
    int ans=0;
    while(bfs())ans+=dfs(st,ed,inf);
    return ans;
}
int n,m,u,v,w;
int mp[105][105];
int dx[4]={1,0,-1,0};
int dy[4]={0,1,0,-1};
int main(){
//	freopen("test.in","r",stdin);
    rd(n),rd(m),st=0,ed=10001;
    memset(head,-1,sizeof(head));
    for(int i=1;i<=n;i++)
    	for(int j=1;j<=m;j++)rd(mp[i][j]);
    for(int i=1;i<=n;i++)
    	for(int j=1;j<=m;j++){
    		if(mp[i][j]==1)ins(0,(i-1)*m+j,inf);
    		else if(mp[i][j]==2)ins((i-1)*m+j,ed,inf);
    		for(int k=0;k<4;k++){
    			int nowx=i+dx[k],nowy=j+dy[k];
				if(nowx<1||nowx>n||nowy<1||nowy>m||mp[i][j]==2)continue;
				if(mp[i][j]!=1||mp[nowx][nowy]!=1)
					ins((i-1)*m+j,(nowx-1)*m+nowy,1);
			}
		}
    print(dinic());
    return 0;
}
