/*
子树有关修改，显然不能用Link-Cut-Tree...
考虑用DFS序，但换根操作显然不能用线段树维护，所以用支持分裂合并的Splay！
我们把DFS序中的入栈出栈分开，在一个点入栈时权值为+val[x]，出栈时权值为-val[x]，这样对于他的子树，影响显然会抵消
这样的话，查询点x到跟的 ∑(x:x->root)val[x]，就相当于前缀和查询 ∑(x:pl[1]->pl[x])val[x]
子树修改，就是打标记。
换根操作，把x换到y，先把x的子树区间分裂开，再把y的子树区间提取，然后把x的子树区间连到y的子树区间最左即可
*/
#include<bits/stdc++.h>
#define ll long long
#define _ 200005
#define fir first
#define sec second
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,fa[_],a[_],x,y;
struct edge{
	int v,nxt;
}e[_];
int eot,head[_];
void ins(int u,int v){
    e[++eot]=(edge){v,head[u]};head[u]=eot;
}
pair<int,int> dfn[_];
int dfs_clock,point[_];
void dfs(int u){
    dfn[u].fir=++dfs_clock;point[dfs_clock]=u;
    for(int i=head[u];i;i=e[i].nxt)dfs(e[i].v);
    dfn[u].sec=++dfs_clock;point[dfs_clock]=-u;
}

//--------splay--------//

struct splay{
	int ch[2],fa,v,sl,sr,type;
	ll sum,tag;
} t[_];
int root,sz;
int wh(int x){return t[t[x].fa].ch[1] == x;}
void update(int x){
    t[x].sum=t[t[x].ch[0]].sum+t[t[x].ch[1]].sum+t[x].v;
    t[x].sl=t[t[x].ch[0]].sl+t[t[x].ch[1]].sl+(t[x].type==1);
    t[x].sr=t[t[x].ch[0]].sr+t[t[x].ch[1]].sr+(t[x].type==-1);
}
void paint(int x,int d){
    t[x].sum+=(ll)d*(t[x].sl-t[x].sr);
    t[x].v+=d*t[x].type;
    t[x].tag+=d;
}
void pushDown(int x){ //printf("pushDown %d\n",x);
    if(t[x].tag){ //puts("yes");
        if(t[x].ch[0])paint(t[x].ch[0],t[x].tag);
        if(t[x].ch[1])paint(t[x].ch[1],t[x].tag);
        t[x].tag=0;
    }
}
void pd(int x){ if(t[x].fa)pd(t[x].fa);pushDown(x);}
void rotate(int x){
    int f=t[x].fa,g=t[f].fa,c=wh(x);
    if(g)t[g].ch[wh(f)]=x;t[x].fa=g;
    t[f].ch[c]=t[x].ch[c^1];t[t[f].ch[c]].fa=f;
    t[x].ch[c^1]=f;t[f].fa=x;
    update(f);update(x);
}
void splay(int x,int tar){
    pd(x);
    for(;t[x].fa!=tar;rotate(x))
        if(t[t[x].fa].fa != tar)rotate(wh(x)==wh(t[x].fa)?t[x].fa:x);
    if(tar==0)root=x;
}
void build(int &x,int l,int r,int f){
    int mid=(l+r)>>1;x=mid;
    t[x].fa=f;
    if(point[x]>0)t[x].type=1,t[x].v=a[point[x]];
    else t[x].type=-1,t[x].v=-a[-point[x]];
    if(l<mid)build(t[x].ch[0],l,mid-1,x);
    if(mid<r)build(t[x].ch[1],mid+1,r,x);
    update(x);
}
int pre(int x){
    x=t[x].ch[0];
	while(t[x].ch[1])x=t[x].ch[1];
	return x;
}
int nex(int x){
    x=t[x].ch[1];
	while(t[x].ch[0])x=t[x].ch[0];
	return x;
}
void split(int &p,int &x){
    splay(p,0);p=pre(p);
    splay(x,0);x=nex(x);
    splay(p,0);splay(x,p);
}
ll query(int u){ 
    int p=dfn[1].fir,x=dfn[u].fir;
    split(p,x);
    return t[t[x].ch[0]].sum;
}
void change(int u,int far){
    int p=dfn[u].fir,x=dfn[u].sec;
    split(p,x);
    int q=t[x].ch[0];
    t[x].ch[0]=t[q].fa=0;
    update(x);update(p);
    p=dfn[far].fir;splay(p,0);
    x=nex(p);splay(x,p);
    t[x].ch[0]=q;t[q].fa=x;
    update(x);update(p);
}
void modify(int u,int d){
    int p=dfn[u].fir,x=dfn[u].sec;
    split(p,x);
    paint(t[x].ch[0],d);
}

//--------splay--------//

int main(){
    n=read();char s[2];int  tmp;
    for(int i=2;i<=n;i++){
    	tmp=read(),ins(tmp,i);
	}
    for(int i=1;i<=n;i++)a[i]=read();
    dfs_clock=1;
	dfs(1);
	dfs_clock++;
    build(root,1,dfs_clock,0);
    m=read();
    for(;m--;){ 
        scanf("%s",s);x=read();
        if(s[0]=='Q')printf("%lld\n",query(x));
        else if(s[0]=='C')change(x,read());
        else modify(x,read());
    }
}
