//first we know that when he can use trains,he do will use trains without limits
//so we can let all the points connectted by tracks be one point
//and when there is no trains to use,he will choose a way that the lowest limit is the biggest
//so we can build the max-generate-tree and use Beizeng
//then use big simulation,he will pick gold as much as he can
//by Angela Balzac
#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)
template<class T>bool upmin(T &a,T b){return a>b?a=b,1:0;}
template<class T> T Min(T a,T b){return a<b?a:b;}
typedef long long LL;
int getx(){
	char c;int x;bool pd=false;
	for(c=getchar();c!='-'&&(c<'0'||c>'9');c=getchar());
	if(c=='-') pd=true,c=getchar();
	for(x=0;c>='0'&&c<='9';c=getchar())x=(x<<3)+(x<<1)+c-'0';
	return pd?-x:x;
}
const LL INF=~0LLU>>1;
const int POW=16;
const int MAX_N=100500;
int n,m,q,order[MAX_N];
int b[MAX_N],bel[MAX_N],train[MAX_N];
struct Edge{int x,y,w;} e[MAX_N*2];
bool cmp(const Edge &a,const Edge &b){return a.w>b.w;}
void init(){
	n=getx(),m=getx(),q=getx();
	rep(i,1,n) order[i]=getx();
	rep(i,1,n) bel[i]=i,b[i]=getx();
	rep(i,1,m) e[i].x=getx(),e[i].y=getx(),e[i].w=getx();
	int minid=n;
	rep(i,1,q) train[i]=getx(),upmin(minid,train[i]);
	rep(i,1,q) bel[train[i]]=bel[minid];
}
int fa[MAX_N];
int getfa(int v){return fa[v]==v?v:fa[v]=getfa(fa[v]);}
int first[MAX_N],next[2*MAX_N],to[2*MAX_N],w[2*MAX_N],tal=0;
void tjb(int x,int y,int c){
	next[++tal]=first[x];
	to[first[x]=tal]=y;
	w[tal]=c;
}
void kruskal(){
	std::sort(e+1,e+m+1,cmp);
	rep(i,1,n) fa[i]=i;
	int last=n-(q<1?0:(q-1))-1;
	rep(i,1,m){
		int u=bel[e[i].x],v=bel[e[i].y];
		int A=getfa(u),B=getfa(v);
		if(A==B) continue;
		fa[A]=B,last--;
		if(u>v) u^=v^=u^=v;
		tjb(u,v,e[i].w);
		tjb(v,u,e[i].w);
		if(last==0) break;
	}
}
int deep[MAX_N];
int f[MAX_N][POW+1],g[MAX_N][POW+1];//f is fa on 2^i, g is the min on the way to fa
void dfs(int v,int fa,int dep){
	deep[v]=dep;
	rep(i,1,POW) f[v][i]=f[f[v][i-1]][i-1];
	rep(i,1,POW) g[v][i]=Min(g[v][i-1],g[f[v][i-1]][i-1]);
	for(int k=first[v];k;k=next[k]){
		if(to[k]==fa) continue;
		f[to[k]][0]=v,g[to[k]][0]=w[k];
		dfs(to[k],v,dep+1);
	}
}
LL MinW(int x,int y){
	x=bel[x],y=bel[y];
	if(x==y) return INF;
	LL res=INF;
	if(deep[x]<deep[y]) x^=y^=x^=y;
	int delta=deep[x]-deep[y];
	if(delta) rep(i,0,POW) if(delta&(1<<i)){
		upmin(res,(LL)g[x][i]);
		x=f[x][i];
	}
	if(x!=y){
		per(i,POW,0)if(f[x][i]!=f[y][i]){
			upmin(res,(LL)Min(g[x][i],g[y][i]));
			x=f[x][i],y=f[y][i];
		}
		upmin(res,(LL)Min(g[x][0],g[y][0]));
	}
	return res;
}
void solve(){
	int Now=0,Pre=order[1];LL gold=0,sale=0;
	if(b[order[1]]>=0) gold+=b[order[1]];
	else puts("0");//if the first person want to sell,say "fuck" to him and leave
	rep(i,2,n){
		Now=order[i];
		if(b[Now]>0) gold=Min(gold,MinW(Pre,Now))+(LL)b[Now];//buy as much as he can take
		if(b[Now]<0){
			gold=Min(gold,MinW(Pre,Now));//find the lowest on its way
			printf("%lld\n",sale=Min(gold,(LL)-b[Now]));//sell as much as he has
			gold-=sale;
		}
		Pre=Now;
	}
}
int main(){
	init();
	kruskal();
	dfs(1,0,0);
	solve();
}
