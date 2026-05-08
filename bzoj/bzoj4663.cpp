//https://www.cnblogs.com/Konjakmoyu/p/6649501.html
//建了inf反向边，就不会同一路径的割了，因为并不会更好.
#include<bits/stdc++.h>
#define Maxn 110
#define Maxm 2600
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
const ll INF=(ll)3000*(ll)1e9;
ll mymin(ll x,ll y) {
	return x<y?x:y;
}
struct node {
	int x,y,o,next;
	ll f;
	bool p;
} t[Maxm*2];
bool vis[Maxn];
int head[Maxn],eot;
void ins(int x,int y,ll f) {
	t[++eot]=(node){x,y,eot+1,head[x],f,1};
	head[x]=eot;
	t[++eot]=(node){y,x,eot-1,head[y],INF,1};
	head[y]=eot;
}
void dfs(int x) {
	vis[x]=1;
	for(int i=head[x]; i; i=t[i].next) {
		if(i%2==0) continue;
		int y=t[i].y;
		if(!vis[y]) dfs(y);
	}
}
int st,ed;
int dis[Maxn];
queue<int > q;
bool bfs() {
	for(int i=1; i<=ed; i++) dis[i]=-1;
	while(!q.empty()) q.pop();
	dis[st]=0;
	q.push(st);
	while(!q.empty()) {
		int x=q.front();
		for(int i=head[x]; i; i=t[i].next) if(t[i].p&&t[i].f>0) {
				int y=t[i].y;
				if(!vis[y]) continue;
				if(dis[y]==-1) {
					dis[y]=dis[x]+1;
					q.push(y);
				}
			}
		q.pop();
	}
	if(dis[ed]==-1) return 0;
	return 1;
}
ll ffind(int x,ll flow) {
	if(x==ed) return flow;
	ll now=0;
	for(int i=head[x]; i; i=t[i].next) if(t[i].p&&t[i].f>0) {
			int y=t[i].y;
			if(dis[y]==dis[x]+1) {
				ll a=ffind(y,mymin(flow-now,t[i].f));
				t[i].f-=a;
				t[t[i].o].f+=a;
				now+=a;
			}
			if(now==flow) break;
		}
	if(now==0) dis[x]=-1;
	return now;
}
void output() {
	for(int i=1; i<=eot; i++) if(t[i].p) {
			printf("%d -> %d %lld\n",t[i].x,t[i].y,t[i].f);
		}
	printf("\n");
}
ll ans=0;
void max_flow() {
	while(bfs()) {
		ans+=ffind(st,INF);
		if(ans>=INF) break;
	}
}
int main() {
	int n=read(),m=read();eot=0;
	memset(head,0,sizeof(head));
	for(int i=1; i<=m; i++) {
		int x=read()+1,y=read()+1;
		ll f=read();ins(x,y,f);
	}
	for(int i=1; i<=n; i++) vis[i]=0;
	vis[1]=1;
	dfs(1);
	for(int i=1; i<=eot; i+=2) if(vis[t[i].x]==0) t[i].p=t[t[i].o].p=0;
	st=1;
	ed=n;
	// output();
	max_flow();
	if(ans>=INF) printf("-1\n");
	else printf("%lld\n",ans);
	return 0;
}
