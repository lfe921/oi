/*
二分答案. 
判断是否能取出N-K+1个小于等于ans的数. 
但是能取出N-K+1个小于等于ans的数，不代表能取出K个大于等于ans的数. 
注意，最后得到的ans是最小的存在N-K个比它小的数的数. 
如果连最小的ans都取不到，那么更大的ans也取不到. 
于是二分答案+二分图匹配(网络流)  
*/

//二分图 
#include<bits/stdc++.h>
#define maxn 510
using namespace std;
int n,m,num,k,tot;
struct node {
	int w,x,y;
} q[100010];
int a[maxn][maxn],b[maxn][maxn],lk[maxn];
bool vis[maxn];
bool find(int x) {
	for (int i=1; i<=m; i++){
		if (a[x][i] && !vis[i]) {
			vis[i]=1;
			if (!lk[i] || find(lk[i])) {
				lk[i]=x;
				return 1;
			}
		}
	}
	return 0;
}
bool check(int x) {
	memset(lk,0,sizeof(lk));
	memset(a,0,sizeof(a));
	for (int i=1; i<=tot; i++) 
		if(q[i].x!=q[x].x&&q[i].y!=q[x].y&&q[i].w<=q[x].w)
			a[q[i].x][q[i].y]=1;
	int ans=0;
	for (int i=1; i<=n; i++) {
		memset(vis,0,sizeof(vis));
		if (find(i)) ans++;
	}
	if (ans>=n-k) return 1;
	else return 0;
}
bool cmp(node x,node y) {return x.w<y.w;}
void init(){
	scanf("%d%d%d",&n,&m,&k);
	for (int i=1; i<=n; i++) {
		for (int j=1; j<=m; j++) {
			scanf("%d",&a[i][j]);
			q[++tot]=(node){a[i][j],i,j};
		}
	}
	sort(q+1,q+tot+1,cmp);
}
void B_S(){
	int l=1,r=tot,ans=0;
	while (l<=r) {
		int mid=(l+r)/2;
		if (check(mid)) ans=mid,r=mid-1;
		else l=mid+1;
	}
	printf("%d\n",q[ans].w);
}
int main() {
	init();
	B_S();
	return 0;
}

//网络流. 
/*
#include<bits/stdc++.h>
using namespace std;
#define INF 1e9+5
#define N 70005
int n,m,k,d[N],cur[N],S,T,cnt,z[255][255],head[N];
bool vis[N];
queue<int>q;
struct edges{
    int fr,to,cap,flow,next;
}e[4*N];
void inser(int u,int v,int c){
    e[cnt]=(edges){u,v,c,0,head[u]};head[u]=cnt++;
    e[cnt]=(edges){v,u,0,0,head[v]};head[v]=cnt++;
}
bool bfs(){
    memset(vis,0,sizeof(vis)); 
    vis[S]=1; q.push(S); d[S]=0;
    while(!q.empty()){
        int x=q.front(); q.pop();
        for(int i=head[x];i>=0;i=e[i].next)
            if(!vis[e[i].to] && e[i].cap>e[i].flow) vis[e[i].to]=1,d[e[i].to]=d[x]+1,q.push(e[i].to);
    }
    return vis[T];
}
int dfs(int x,int a){
    if(x==T || !a) return a;
    int f,flow=0;
    for(int& i=cur[x];i>=0;i=e[i].next)
        if(d[e[i].to]==d[x]+1 && (f=dfs(e[i].to,min(a,e[i].cap-e[i].flow)))>0){
          e[i].flow+=f; flow+=f; e[i^1].flow-=f; a-=f;
        if(!a) break;
        }
    return flow;
}
int maxflow(){
    int flow=0;
    while(bfs()){
        for(int i=S;i<=T;i++) cur[i]=head[i];
        flow+=dfs(S,INF);
    }
    return flow;
}
void build(int x){
    memset(head,-1,sizeof(head)); cnt=0;
    for(int i=1;i<=n;i++) inser(S,i,1);
    for(int i=1;i<=m;i++) inser(i+n,T,1);
    for(int i=1;i<=n;i++)
       for(int j=1;j<=m;j++)
         if(z[i][j]<=x) inser(i,j+n,1);
} 
int main(){
    scanf("%d%d%d",&n,&m,&k); 
    S=0; T=n+m+1;
    for(int i=1;i<=n;i++)
       for(int j=1;j<=m;j++)
          scanf("%d",&z[i][j]);
    int l=1,r=INF;
    while(l<r){
        int mid=(l+r)>>1; build(mid);
        if(maxflow()<n-k+1) l=mid+1;
        else r=mid;
    }
    printf("%d\n",l);
    return 0;
}
*/ 
