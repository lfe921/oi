#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0;char ch=getchar();for(;ch<'0'||ch>'9';ch=getchar());
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';return x;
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
    inline void pint(int x,bool fg=1){
        if(x==0) {pc(48);pc('\n'); return;}
        if(x<0) {pc('-'); x=-x;} 
        char *s=ib::b;
        while(x) *(++s)=x%10, x/=10;
        while(s!=ib::b) pc((*(s--))+48);
        if(fg)pc('\n');else pc(' ');
    }
}
int n,Q,a[100005],head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[100005][20],pos[100005],idx[100005],dfn;
int siz[100005],dep[100005];
struct trie{
	int son[2],sum;
}t[8000005];
int sz,root[200005];
void insert(int &id,int pa,int val,int depth){
	t[id=++sz]=t[pa],t[id].sum++;
	if(depth<0)return;bool op=val&(1<<depth);
	insert(t[id].son[op],t[pa].son[op],val,depth-1);
}
int query(int ql,int qr,int val,int depth){
	if(depth<0)return 0;bool op=val&(1<<depth);
	int vv=t[t[qr].son[op^1]].sum-t[t[ql].son[op^1]].sum;
	if(vv<=0)return query(t[ql].son[op],t[qr].son[op],val,depth-1);
	else return (1<<depth)+query(t[ql].son[op^1],t[qr].son[op^1],val,depth-1);
}
void dfs(int x){
	pos[x]=++dfn,idx[dfn]=x;
	siz[x]=1,dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	insert(root[x],root[fa[x][0]],a[x],30);
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x][0])continue;
		fa[e[i].t][0]=x;dfs(e[i].t);
		siz[x]+=siz[e[i].t];
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=17;i>=0;i--)
		if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),Q=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,u,v;i<n;i++)
		u=read(),v=read(),add(u,v);
	dfs(1);
	for(int i=1;i<=n;i++)
		insert(root[n+i+1],root[n+i],a[idx[i]],30);
	for(int op,x,y,z,lcaa;Q--;){
		op=read();
		if(op==1){
			x=read(),y=read();
			R::pint(query(root[pos[x]+n],root[pos[x]+siz[x]-1+n+1],y,30));
		}
		else {
			x=read(),y=read(),z=read(),lcaa=lca(x,y);
			R::pint(max(query(root[fa[lcaa][0]],root[x],z,30),query(root[fa[lcaa][0]],root[y],z,30)));
		}
	}
	return 0;
}
