#include<bits/stdc++.h>
#define maxn 1000005
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define ls son[x][0]
#define rs son[x][1]
#define is(x) (x==son[fa[x]][1])
#define inf 0x3f3f3f3f
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return f==1?x:-x;
}
int src[maxn],n,m;
struct Splay {
	int fa[maxn],son[maxn][2],root;
	int siz[maxn],num[maxn];
	void pushup(int x){
		siz[x]=siz[ls]+siz[rs]+num[x];
	}
	void link(int x,int y,int d){
		son[y][d]=x,fa[x]=y;
	}
	void rotate(int x){
		int y=fa[x],z=fa[y],k=is(x);
		link(son[x][!k],y,k);
		link(x,z,is(y));
		link(y,x,!k);
		fa[0]=0,son[0][0]=son[0][1]=0;
		pushup(y);
	}
	void splay(int x,int d=0) {
		int y,z;
		while(fa[x]!=d) {
			y=fa[x],z=fa[y];
			if(z==d)rotate(x);
			else rotate(is(x)==is(y)?y:x),rotate(x);
		}
		pushup(x);
		if(!d)root=x;
	}
	int pred(int x) {
		splay(x);
		for(x=ls; rs; x=rs);
		return x;
	}
	int succ(int x) {
		splay(x);
		for(x=rs; ls; x=ls);
		return x;
	}
	int build(int L,int R) {
		int mid=(L+R)>>1,l=0,r=0;
		if(L<mid)l=build(L,mid-1);
		if(mid<R)r=build(mid+1,R);
		mid=src[mid],num[mid]=1;
		link(l,mid,0),link(r,mid,1);
		pushup(mid);
		return mid;
	}
	void init() {
		root=build(1,n);
		link(n+1,src[1],0),link(n+2,src[n],1);
	}
	void insert(int d,int x) {
		int suc=succ(d);
		splay(suc,d);
		link(x,suc,0);
		splay(x);
	}
	void remove(int x) {
		int pre=pred(x);
		splay(pre),splay(x,pre);
		link(rs,pre,1);
		splay(rs);
		ls=rs=0;
	}
	void Top(int x) {
		remove(x);
		insert(n+1,x);
	}
	void Bottom(int x) {
		remove(x);
		insert(pred(n+2),x);
	}
	void Insert(int x) {
		int t;
		scanf("%d",&t);
		if(t==0)return ;
		int pre=pred(x),suc=succ(x);
		remove(x);
		if(t==-1)insert(pred(pre),x);
		else insert(suc,x);
	}
	int Ask(int x) {
		splay(x);
		return siz[ls];
	}
	int Query(int k) {
		int x=root;
		while(siz[ls]+1!=k) {
			if(siz[ls]>=k)x=ls;
			else k-=(siz[ls]+1),x=rs;
		}
		return x;
	}
} splay;
char s[10];
int a,b;
int main(){
	scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&src[i]);
    splay.init();
    while(m--){
        scanf("%s%d",s,&a);
        if(s[0]=='T')splay.Top(a);
        else if(s[0]=='B')splay.Bottom(a);
        else if(s[0]=='I')splay.Insert(a);
        else if(s[0]=='A')printf("%d\n",splay.Ask(a));
        else printf("%d\n",splay.Query(a));
    }
    return 0;
}
/*
1、把编号为S的书放到最上面. 
2、把编号为S的书放到最下面. 
3、把编号为S的书前移、后移或者不动. 
4、询问编号为S的书上面有多少本书. 
5、询问第S本书的编号. 
*/
/*
记录一下编号为S的书对应的splay上的节点. 
1、2、3 删掉这本书，新建一个节点，插入对应位置. 
4、把对应节点旋转到根，求左子树大小. 
5、从根开始查找第S小的节点. 
*/
