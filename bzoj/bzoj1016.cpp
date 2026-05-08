/*证明以下定理：一个无向图所有的最小生成树中某种权值的边的数目均相同。
开始时，每个点单独构成一个集合。
首先只考虑权值最小的边，将它们全部添加进图中，并去掉环，
由于是全部尝试添加，那么只要是用这种权值的边能够连通的点，最终就一定能在一个集合中。
那么不管添加的是哪些边，最终形成的集合数都是一定的，且集合的划分情况一定相同。
那么真正添加的边数也是相同的。因为每添加一条边集合的数目便减少1.
那么权值第二小的边呢？我们将之间得到的集合每个集合都缩为一个点，
那么权值第二小的边就变成了当前权值最小的边，也有上述的结论。
因此每个阶段，添加的边数都是相同的。我们以权值划分阶段，那么也就意味着某种权值的边的数目是完全相同的。*/
/*做法。
首先做一遍最小生成树看一下每种权值的边出现了几次。若不能构成生成树输出0.
然后考虑每一个阶段：从小到大处理每一种权值的边，状压枚举所有这种权值的边，
看这种权值的边出现指定次数时能否全部加入当前的森林。若能，则这个阶段的数目+1.
那么答案就是每个阶段的数目的乘积。
*/
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#define mod 31011
using namespace std;
int n,m,cnt,tot,ans=1,sum;
int fa[105];
struct edge {
	int x,y,v;
} e[1005];
struct data {
	int l,r,v;
} a[1005];
inline int read() {
	int x=0;  char ch=getchar();
	while(ch<'0'||ch>'9') {ch=getchar();}
	while(ch>='0'&&ch<='9') {
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x;
}
bool cmp(edge a,edge b) {return a.v<b.v;}
int find(int x) {return x==fa[x]?x:find(fa[x]);}
void dfs(int x,int now,int k) {
	if(now==a[x].r+1) {
		if(k==a[x].v)sum++;
		return;
	}
	int p=find(e[now].x),q=find(e[now].y);
	if(p!=q) {
		fa[p]=q;
		dfs(x,now+1,k+1);
		fa[p]=p;
		fa[q]=q;
	}
	dfs(x,now+1,k);
}
void reset(){for(int i=1; i<=n; i++)fa[i]=i;}
int main() {
	n=read();m=read();reset();
	for(int i=1; i<=m; i++){
		e[i].x=read();e[i].y=read();e[i].v=read();
	}
	sort(e+1,e+m+1,cmp);
	for(int i=1; i<=m; i++) {
		if(e[i].v!=e[i-1].v) {
			a[++cnt].l=i;
			a[cnt-1].r=i-1;
		}
		int p=find(e[i].x),q=find(e[i].y);
		if(p!=q) {
			fa[p]=q;
			a[cnt].v++;
			tot++;
		}
	}
	a[cnt].r=m;
	if(tot!=n-1) {
		printf("0\n");
		return 0;
	}
	reset();
	for(int i=1; i<=cnt; i++) {
		sum=0;
		dfs(i,a[i].l,0);
		ans=(ans*sum)%mod;
		for(int j=a[i].l; j<=a[i].r; j++) {
			int p=find(e[j].x),q=find(e[j].y);
			if(p!=q)fa[p]=q;
		}
	}
	printf("%d\n",ans);
	return 0;
}
