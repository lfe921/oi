#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace R{
    char ch,B[1<<23],*S=B,*T=B;
    #define getc() (S==T&&(T=(S=B)+fread(B,1,1<<20,stdin),S==T)?0:*S++)
    #define isd(c) (c>='0'&&c<='9')
    #define isc(c) ((c>='a'&&c<='z')||(c>='A'&&c<='Z'))
    int aa,bb;int F(){
        while(ch=getc(),!isd(ch)&&ch!='-');ch=='-'?aa=bb=0:(aa=ch-'0',bb=1);
        while(ch=getc(),isd(ch))aa=(((aa<<2)+aa)<<1)+ch-'0';return bb?aa:-aa;
    }
    inline void fl(char *x,int st=0){
        char c=getc();
        int p=st-1;
        while(!isc(c)&&!isd(c)&&c!='-')c=getc();
        while(isc(c)||isd(c)||c=='-')x[++p]=c,c=getc();
        x[++p]=0;
    }
    #define gi F()
    #define BUFSIZE 5000000
    namespace fob {char b[BUFSIZE]={},*f=b,*g=b+BUFSIZE-2;}
    #define pob (fwrite(fob::b,sizeof(char),fob::f-fob::b,stdout),fob::f=fob::b,0)
    #define pc(x) (*(fob::f++)=(x),(fob::f==fob::g)?pob:0)
    struct foce {~foce() {pob; fflush(stdout);}} _foce;
    namespace ib {char b[100];}
    inline void pint(ll x,bool fg=1){
        if(x==0) {pc(48);pc('\n'); return;}
        if(x<0) {pc('-'); x=-x;} 
        char *s=ib::b;
        while(x) *(++s)=x%10, x/=10;
        while(s!=ib::b) pc((*(s--))+48);
        if(fg)pc('\n');else pc(' ');
    }
}
struct node{
	ll a[55];
	node() {for(int i=0;i<=50;i++)a[i]=0;}
	node operator ^ (node b){
		node ret;
		for(int i=0;i<=50;i++)ret.a[i]=max(a[i],b.a[i]);
		return ret;
	}
	node operator * (node b){
		node ret;
		for(int i=0;i<=50;i++)
			for(int j=0;j<=50-i;j++)
				ret.a[i+j]=max(ret.a[i+j],a[i]+b.a[j]);
		return ret;
	}
}Read,a[20005],ans_chain,ans_tree;
int n,m,A,B,Q,X=(1<<16),Y=2147483647;
int get(){
	A=((A^B)+B/X+B*X)&Y;
	B=((A^B)+A/X+A*X)&Y;
	return (A^B)%Q;
}
void READ(){
	for(int i=1;i<=m;i++)Read.a[i]=get();
	sort(Read.a+1,Read.a+1+m);
}
int head[20005],eot;
struct edge{
	int t,nxt;
}e[20005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
}
int siz[20005],son[20005],fa[20005];
void dfs1(int x){
	siz[x]=1;
	for(int i=head[x];i;i=e[i].nxt){
		dfs1(e[i].t),siz[x]+=siz[e[i].t];
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
int top[20005],in[20005],out[20005],idx[20005],dfn;
void dfs2(int x,int topp){
	top[x]=topp,in[x]=++dfn,idx[dfn]=x;
	if(son[x])dfs2(son[x],topp);
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=son[x])dfs2(e[i].t,e[i].t);
	out[x]=dfn;
}
struct seg_tree{
	int l,r;
	node v0,v1;	//v0: 单独在某个点分配i个人的最大收益. 
				//v1: 分配i个人的最大收益. 
}s[80000];
void update(int id){
	int lid=id<<1,rid=lid|1;
	s[id].v0=s[lid].v0^s[rid].v0;
	s[id].v1=s[lid].v1*s[rid].v1;
}
void build(int id,int l,int r){
	s[id].l=l,s[id].r=r;
	if(l==r){
		s[id].v0=s[id].v1=a[idx[l]];
		return;
	}
	int mid=(l+r)>>1;
	build(id<<1,l,mid);
	build(id<<1|1,mid+1,r);
	update(id);
}
void modify(int id,int po){
	if(s[id].l==s[id].r){
		s[id].v0=s[id].v1=Read;
		return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=po)modify(id<<1,po);
	else modify(id<<1|1,po);
	update(id);
}
void query_chain(int id,int l,int r){
	if(s[id].l==l&&s[id].r==r){
		ans_chain=ans_chain^s[id].v0;
		return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)query_chain(id<<1,l,r);
	else if(mid<l)query_chain(id<<1|1,l,r);
	else query_chain(id<<1,l,mid),query_chain(id<<1|1,mid+1,r);
}
void Q_chain(int u,int v){
	if(u==v)return;u=fa[u];
	for(;top[u]!=top[v];u=fa[top[u]])
		query_chain(1,in[top[u]],in[u]);
	query_chain(1,in[v],in[u]);
}
void query_tree(int id,int l,int r){
	if(s[id].l==l&&s[id].r==r){
		ans_tree=ans_tree*s[id].v1;
		return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)query_tree(id<<1,l,r);
	else if(mid<l)query_tree(id<<1|1,l,r);
	else query_tree(id<<1,l,mid),query_tree(id<<1|1,mid+1,r); 
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),A=read(),B=read(),Q=read();
	for(int i=2;i<=n;i++)fa[i]=read(),add(fa[i],i);
	for(int i=1;i<=n;i++)READ(),a[i]=Read;
	dfs1(1),dfs2(1,1),build(1,1,n);
	for(int _Q=read(),op,x,y;_Q--;){
		op=read(),x=read();
		if(op==0)READ(),modify(1,in[x]);
		else {
			y=read(),ans_chain=ans_tree=node();
			Q_chain(x,y),query_tree(1,in[x],out[x]);
			R::pint((ans_chain*ans_tree).a[m]);
		}
	}
	return 0;
}
