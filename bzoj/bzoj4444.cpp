//法一. 
/*
首先离散化, 然后破环成链, 那么覆盖住所有边防站相当于再链中覆盖一段[l,l+n], 
那么强制选择第i为战士就相当于强制左边界为a[i], a[i]表示第i个战士覆盖的左边界. 
另外可以发现，任意两个答案之间不会相差超过1. 
那么可以令f[i]表示左端点<=i时右端点的最大值，那么覆盖[l,l+n]相当于从i，一路沿着i->f[i]走直到i>=l+n，那么步数就相当于最小覆盖上数. 
发现这构成了一颗树，因此相当于求树中走到一个点的步数。直接暴力求步数即可，因为相差在1以内. 
*/ 
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#define N 200005
using namespace std;

int n,m,cnt,tp,len,a[N],b[N],ans[N],num[N<<1],f[N<<2],fst[N<<2],nxt[N<<2],stk[N<<2];
int read(){
	int x=0; char ch=getchar();
	while (ch<'0' || ch>'9') ch=getchar();
	while (ch>='0' && ch<='9'){ x=x*10+ch-'0'; ch=getchar(); }
	return x;
}
int find(int x){
	int l=1,r=cnt,mid;
	while (l<r){
		mid=(l+r)>>1;
		if (num[mid]<x) l=mid+1; else r=mid;
	}
	return l;
}
void up(int &x,int y){ if (y>x) x=y; }
void dfs(int x){
	stk[++tp]=x; int p;
	if (x<=cnt)
		for (ans[x]=len; ; ans[x]++)
			if (stk[tp-ans[x]]>=x+cnt) break;
	for (p=fst[x]; p; p=nxt[p]) dfs(p);
	tp--;
}
int main(){
	n=read(); int i=read();
	for (i=1; i<=n; i++){
		num[++m]=a[i]=read(); num[++m]=b[i]=read();
	}
	sort(num+1,num+m+1);
	cnt=1;
	for (i=2; i<=m; i++)
		if (num[i]!=num[cnt]) num[++cnt]=num[i];
	m=cnt<<1;
	for (i=1; i<=n; i++){
		a[i]=find(a[i]); b[i]=find(b[i]);
		if (a[i]<b[i]){
			up(f[a[i]],b[i]); up(f[a[i]+cnt],b[i]+cnt);
		} else{
			up(f[1],b[i]); up(f[a[i]],b[i]+cnt); up(f[a[i]+cnt],m);
		}
	}
	for (i=2; i<=m; i++) up(f[i],f[i-1]);
	for (i=1; i<m; i++){
		nxt[i]=fst[f[i]]; fst[f[i]]=i;
	}
	len=-1;
	for (i=1; i<=cnt; i=f[i]) len++;
	dfs(m);
	for (i=1; i<=n; i++) printf("%d ",ans[a[i]]);
	return 0;
}
//法二.
/*
每一个区间都不能被其他区间所包含，也就是如果li<lj那么一定满足ri<rj，然后就可以贪心一下.
对于区间[l,r]，可以在区间找到一个li，使得这个li的右端点ri最大，然后继续寻找.
这样可以按照左端点排序，然后每一个战士要找的下一个战士都是确定的。这样预处理出来.
求解有多少战士的话，可以用倍增，f[i][j]表示从i点走2j步到达的点，如果f[i][j]所到达的点没有超出m，就可以从i点走2j步，到达下一个点。 继续寻找.
*/
/*
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<set>
using namespace std;
const int MAXN = 400100;
const int INF = 0x7fffffff;
struct Peo {
	int l,r,id;
	bool operator < (const Peo &a) const {return l < a.l;}
} p[MAXN];
int f[MAXN][30],ans[MAXN];//f[i][j]表示从i点走2^j步到达的点
int tot,n,m;
set< pair<int,int> >s;
int read() {
	int x = 0,f = 1;
	char ch = getchar();
	while (ch<'0'||ch>'9') {if (ch=='-') f=-1;ch = getchar();}
	while (ch>='0'&&ch<='9') {x = x*10+ch-'0';ch = getchar();}
	return x*f;
}
void work(int x) {
	int d = p[x].id, L = p[x].l+m;
	for (int i=20; i>=0; --i)
		if (f[x][i])
			if (p[f[x][i]].r<L)
				x = f[x][i],ans[d] += (1<<i);
}
int main() {
	n = read(),m = read();
	for (int x,y,i=1; i<=n; ++i) {
		x = read(), y = read();
		if (y<x) y += m;
		p[++tot].l = x;
		p[tot].r = y;
		p[tot].id = i;
		p[++tot].l = x+m;
		p[tot].r = y+m;
	}
	sort(p+1,p+tot+1);
	s.insert(make_pair(p[tot].l,tot));
	for (int i=tot-1; i; --i) {
		f[i][0] = (--s.upper_bound(make_pair(p[i].r,INF)))->second;
		s.insert(make_pair(p[i].l,i));
	}
	for (int i=1; i<=20; ++i)
		for (int j=tot; j; --j)
			f[j][i] = f[f[j][i-1]][i-1];
	for (int i=1; i<=tot; ++i)
		if (p[i].id) work(i);
	for (int i=1; i<=n; ++i)
		printf("%d ",ans[i]+2);
	return 0;
}
*/
