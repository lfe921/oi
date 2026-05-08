/*
简洁题意：给一棵树，一开始全都是黑点，需要支持翻转某个点的颜色（黑变白或白变黑），并询问最远的黑点点对的距离. 
括号序列是啥？其实就是第一次访问一个点时加一个左括号，把这个点放在这，继续访问他的儿子，最后离开这个点的时候加一个右括号. 
(这不就是dfs序么= =（gjr神犇：“不！dfs序只有进去的那个序”），都用它维护子树来着……之前还一直以为是今年WC营员交流中提到过的欧拉旅游序啥的……). 
括号序列有一个神奇的性质：任意两点间的距离即为括号序列中将它们之间可匹配的括号全部去掉后剩下的括号的数量. 
（这个……大家画画图脑补下会发现是正确的），然后本题可以用线段树来解决. 
为了方便，若无特别说明以下内容我们都省略“将可以匹配的括号删除”这句话. 
线段树按照括号序列建树。有一件显然的事情，对于括号序列的一段区间，将可匹配的括号全部去掉后，剩下的括号一定是长这样：“））））））（（（（（（（（”. 
对于线段树上每个结点，我们需要维护七个信息: 
	左括号的和右括号的个数（当然是把能匹配的都删掉之后剩下的）, 
	所有黑点到左端点的括号数量的最大值(l1)，所有黑点到左端点左括号与右括号的数量的差值的最大值(l2), 
	所有黑点到右端点的括号数量的最大值(r1)，所有黑点到右端点右括号与左括号的数量的差值的最大值(r2)，以及最远的黑点点对的距离. 
线段数结点的合并: 跟连续最大和略像但还是有差别。两种括号的数量很好维护，将能匹配的减去即可. 
最远黑点点对，除了两个子区间的最大值,还可能是: 
跨越了这个区间，即左区间的r1+右区间的l2（左区间的左括号数较多） 或是  左区间的r2+右区间的l1（右区间的左括号数较多）（从这里可以看出维护“差值的最大值”的用处）. 
剩下的信息维护与此类似. 
*/
#include<bits/stdc++.h>
#define _ 100005
#define __ 200005
#define ___ 300005
#define ____ 1200005
#define lid id<<1
#define rid lid|1
#define Max(a,b,c) max(a,max(b,c))
#define maX(a,b,c,d) max(max(a,b),max(c,d))
#define inf 2147483647
using namespace std;
int max(int a,int b,int c){return max(a,max(b,c));}
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,blacktot,eot,Q,head[_];
bool b[_];
struct edge{
	int t,nxt;
}e[__];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int dfn,vis[___],from[_];
void dfs(int x,int pa){
	vis[++dfn]=-1,vis[++dfn]=x,from[x]=dfn;
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=pa)dfs(e[i].t,x);
	vis[++dfn]=-2;
}
struct seg_tree{
	int l,r,lmx,lmn,rmx,rmn,ll,rr,dis;
	//l:左端点 r:右端点 ll:左边最大 rr:右边最大 dis:总体最大.  
	//lmx：max{a+b | S’(a,b) 是 S 的一个前缀，且有一个黑点紧接在 S 之后}. 
	//lmn：max{b-a | S’(a,b) 是 S 的一个前缀，且有一个黑点紧接在 S 之后}. 
	//rmx：max{a+b | S’(a,b) 是 S 的一个后缀，且 S’ 紧接在一个黑点之后}. 
	//rmn：max{a-b | S’(a,b) 是 S 的一个后缀，且 S’ 紧接在一个黑点之后}. 
}s[____];
/*
对于 S = S1 + S2，其中 S1(a, b)、S2(c, d)、S(e, f). 
rmx(S) = max{rmx(S1)-c+d, rmn(S1)+c+d, rmx(S2)}. 
rmn(S) = max{rmn(S1)+c-d, rmn(S2)}. 
lmx(S) = max{lmx(S2)-b+a, lmn(S2)+b+a, lmx(S1)}. 
lmn(S) = max{lmn(S2)+b-a, lmn(S1)}. 
*/
void update(int id){
	int l=lid,r=rid,a=s[l].ll,b=s[l].rr,c=s[r].ll,d=s[r].rr;
	s[id].dis=maX(s[l].dis,s[r].dis,s[l].rmx+s[r].lmn,s[l].rmn+s[r].lmx);
	if(b<c)s[id].ll=a-b+c,s[id].rr=d;else s[id].ll=a,s[id].rr=b-c+d;
	s[id].rmx=Max(s[r].rmx,s[l].rmx-c+d,s[l].rmn+c+d);
	s[id].rmn=max(s[r].rmn,s[l].rmn+c-d);
	s[id].lmx=Max(s[l].lmx,s[r].lmx-b+a,s[r].lmn+b+a);
	s[id].lmn=max(s[l].lmn,s[r].lmn+b-a);
}
void reset(int id,int x){
	s[id].dis=-inf,s[id].ll=s[id].rr=0;
	if(vis[x]==-1)s[id].rr=1;else 
	if(vis[x]==-2)s[id].ll=1;else 
	if(vis[x]>0&&b[vis[x]])s[id].lmx=s[id].lmn=s[id].rmx=s[id].rmn=0;
	else s[id].lmx=s[id].lmn=s[id].rmx=s[id].rmn=-inf;
}
void build(int id,int l,int r){
	if(l==r){
		s[id].l=l,s[id].r;
		reset(id,l);return;
	}
	int mid=(l+r)>>1;
	build(lid,l,mid);
	build(rid,mid+1,r);
	update(id);
}
void modify(int id,int p){
	if(s[id].l==s[id].r){reset(id,s[id].l);return;}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=p)modify(lid,p);else modify(rid,p);
	update(id);
}
int main(){
	n=read(),blacktot=n;
	for(int i=1;i<=n;i++)b[i]=1;
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1,0);char ss[2];int x;
	build(1,1,dfn);
	for(Q=read();Q--;){
		scanf("%s", ss);
		if(ss[0]=='C'){
			x=read(),b[x]^=1;
			b[x]?blacktot++:blacktot--;
			modify(1,from[x]);
		}
		else {
			if(!blacktot)puts("-1");
			else if(blacktot==1)puts("0");
			printf("%d\n", s[1].dis);
		}
	}
	return 0;
}
