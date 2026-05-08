/*
简述一下做法：
0.先推出斜率优化的动归方程
1.找到当前分治的树结构的重心
2.将分成的子树中含有根节点那部分连重心一并分治
3.将其余子树的点拎出来，按照能走到的最小深度从大到小排序
4.对于每个点，将重心到分治结构的根节点路径上所有的点中能到达的那些点维护一个凸包 然后二分查找
5.对其余子树进行分治
时间复杂度O(nlog^2n)
*/
#include<bits/stdc++.h>
#define ll long long
#define db double
#define _ 200005
#define __ 400005
#define inf 1000000000000000LL
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,fa[_],eot,head[_];
ll p[_],q[_],l[_],dis[_],f[_];
struct edge{
	int t,nxt;ll w;bool use;
}e[_];
void add(int u,int v,ll w){
	e[++eot]=(edge){v,head[u],w,0};head[u]=eot;
}
void predfs(int x){
	for(int i=head[x];i;i=e[i].nxt){
		dis[e[i].t]=dis[x]+e[i].w;
		predfs(e[i].t);
	}
}
int siz[_],dfsxu[_],top;
void getzx(int x,int sz,int &zx){
	siz[x]=1;int mxsz=0;
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].use)continue;
		getzx(e[i].t,sz,zx);
		siz[x]+=siz[e[i].t];
		mxsz=max(mxsz,siz[e[i].t]);
	}
	mxsz=max(mxsz,sz-siz[x]);
	if((mxsz<<1LL)<=sz)zx=x;
}
void dfs(int x){
	dfsxu[++top]=x;
	for(int i=head[x];i;i=e[i].nxt){
		if(!e[i].use)dfs(e[i].t);
	}
}
bool cmp(int aa,int bb){
	return dis[aa]-l[aa]>dis[bb]-l[bb];
}

//--------半平面交--------// 
struct Point{
	ll x,y;
	Point() {}
	Point(ll aa,ll bb):x(aa),y(bb) {}
}s[_];
int topp;
double yy[_];//截距. 
db get_Y(Point aa,Point bb){
	return (db)(aa.y-bb.y)/(aa.x-bb.x);
}
void ins(int x){
	Point tmp=Point(dis[x],f[x]);
	db tt=(_-topp)?get_Y(tmp,s[topp]):inf;
	while((_-topp)>=2&&tt>=yy[topp])tt=get_Y(tmp,s[++topp]);
	s[--topp]=tmp,yy[topp]=tt;
}
Point query(double x){
	int pos=lower_bound(yy+topp,yy+_,x)-yy;return s[pos];
}
//--------半平面交--------//

void dfz(int x,int sz){
	if(sz==1)return;
	int zx;getzx(x,sz,zx);
	for(int i=head[zx];i;i=e[i].nxt)e[i].use=1;
	dfz(x,sz-siz[zx]+1);top=0,topp=_;int now=zx;
	for(int i=head[zx];i;i=e[i].nxt)dfs(e[i].t);
	sort(dfsxu+1,dfsxu+1+top,cmp);
	for(int i=1;i<=top;i++){
		while(now!=fa[x]&&dis[now]>=dis[dfsxu[i]]-l[dfsxu[i]])
			ins(now),now=fa[now];
		if(topp==_)continue;
		Point tmp=query(p[dfsxu[i]]);
		f[dfsxu[i]]=min(f[dfsxu[i]],p[dfsxu[i]]*(dis[dfsxu[i]]-tmp.x)+q[dfsxu[i]]+tmp.y);
	}
	for(int i=head[zx];i;i=e[i].nxt)
		dfz(e[i].t,siz[e[i].t]);
}
int main(){
	n=read();read();
	for(int i=2;i<=n;i++){
		fa[i]=read();ll qoq=read();
		p[i]=read(),q[i]=read(),l[i]=read();
		add(fa[i],i,qoq);
	}
	memset(f,0x3f,sizeof(f));f[1]=0;
	predfs(1);dfz(1,n);
	for(int i=2;i<=n;i++)printf("%lld\n", f[i]);
	return 0;
}
/*
7 3
1 2 20 0 3
1 5 10 100 5
2 4 10 10 10
2 9 1 100 10
3 5 20 100 10
4 4 20 0 10
*/
