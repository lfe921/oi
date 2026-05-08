//讲的太好了:https://blog.bill.moe/bzoj5210-block/#more 
#include<bits/stdc++.h>
#define ll long long
using namespace std;
namespace R{
    char ch,B[1<<23],*S=B,*T=B;
    #define getc() (S==T&&(T=(S=B)+fread(B,1,1<<20,stdin),S==T)?0:*S++)
    #define isd(c) (c>='0'&&c<='9')
    #define isc(c) ((c>='a'&&c<='z')||(c>='A'&&c<='Z'))
    ll aa,bb;ll F(){
        while(ch=getc(),!isd(ch)&&ch!='-');ch=='-'?aa=bb=0:(aa=ch-'0',bb=1);
        while(ch=getc(),isd(ch))aa=(((aa<<2)+aa)<<1)+ch-'0';return bb?aa:-aa;
    }
    inline void fl(char *x,ll st=0){
        char c=getc();
        ll p=st-1;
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
/*#include <sys/mman.h>
struct IObuf{
	char *buf;
	IObuf() : buf((char*)mmap(0, 1<<28, PROT_READ, MAP_PRIVATE, fileno(stdin), 0)) {}
	operator int(){
		ll ret = 0, flag = 0;
		while (*buf < 48)	if (*buf++ == 45)	flag = 1;
		while (*buf > 32)	ret = ret*10+*buf++-48;
		return flag ? -ret : ret;
	}
} io;*/

//IObuf本机不可用,本机可替换为: 
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
#define io read()

ll n,m,v[200005],head[200005],eot;
struct edge{
	ll t,nxt;
}e[400005];
void add(ll u,ll v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
ll son[200005],fa[200005],siz[200005],dep[200005];
void dfs1(ll x){
	siz[x]=1,dep[x]=dep[fa[x]]+1;
	for(ll i=head[x];i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		fa[e[i].t]=x,dfs1(e[i].t),siz[x]+=siz[e[i].t];
		if(siz[e[i].t]>siz[son[x]])son[x]=e[i].t;
	}
}
ll top[200005],idx[200005],dfn;
vector<int> chain[200005],Top;
bool cmp(ll x,ll y){return dep[x]>dep[y];}
void dfs2(ll x,ll topp){
	top[x]=topp,idx[x]=++dfn;
	chain[topp].push_back(x);
	if(x==topp)Top.push_back(x);
	if(!son[x])return;
	dfs2(son[x],topp);
	for(ll i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x]&&e[i].t!=son[x])dfs2(e[i].t,e[i].t);
}
ll f[200005];
struct heap{
	priority_queue<ll> add,del;
	void push(ll x) {add.push(x);}
	void erase(ll x) {del.push(x);}
	ll top(){
		while(!del.empty()&&add.top()==del.top())add.pop(),del.pop();
		return add.empty()?0:add.top();
	}
}g[200005];
int sz,root[200005];
struct val{
	ll a,b,c,d;
	val(ll a=0,ll b=0,ll c=0,ll d=0):a(a),b(b),c(c),d(d) {}
	ll f() {return max(0LL,max(a,c));}
	ll g() {return max(0LL,max(b,d));}
	val operator + (const val &B) const {
		val ret;
		ret.a=a+B.a;
		ret.b=max(b,a+B.b);
		ret.c=max(0LL,max(B.c,B.a+c));
		ret.d=max(0LL,max(c+B.b,max(d,B.d)));
		return ret;
	}
};
struct seg_tree{
	int l,r,ls,rs;val v;
	seg_tree(int l=0,int r=0):l(l),r(r) {ls=rs=0;}
}s[800005];
void build(int &id,ll l,ll r,ll top){
	if(!id)id=++sz;
	s[id].l=l,s[id].r=r,s[id].ls=s[id].rs=0;
	if(l==r){
		ll x=chain[top][l-1];
		s[id].v.a=f[x]+v[x];
		s[id].v.b=f[x]+v[x];
		s[id].v.c=0;
		s[id].v.d=g[x].top();
		idx[x]=l;
		return;
	}
	ll mid=(l+r)>>1;
	build(s[id].ls,l,mid,top);
	build(s[id].rs,mid+1,r,top);
	s[id].v=s[s[id].rs].v+s[s[id].ls].v;
}
void modify(ll id,ll po,val vv){
	if(s[id].l==s[id].r){s[id].v=vv;return;}
	ll mid=(s[id].l+s[id].r)>>1;
	if(mid>=po)modify(s[id].ls,po,vv);
	else modify(s[id].rs,po,vv);
	s[id].v=s[s[id].rs].v+s[s[id].ls].v;
}
val query(ll id,ll l,ll r){
	if(s[id].l==l&&s[id].r==r)return s[id].v;
	ll mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)return query(s[id].ls,l,r);
	else if(mid<l)return query(s[id].rs,l,r);
	return query(s[id].rs,mid+1,r)+query(s[id].ls,l,mid);
}
void change(ll x,ll vv){
	v[x]=vv;
	for(ll y=top[x];fa[y];x=fa[y],y=top[x]){
		val tmp=s[root[y]].v;
		modify(root[y],idx[x],(val){f[x]+v[x],f[x]+v[x],0,g[x].top()});
		f[fa[y]]+=s[root[y]].v.f()-tmp.f();
		g[fa[y]].erase(tmp.g());
		g[fa[y]].push(s[root[y]].v.g());
	}
	modify(root[top[x]],idx[x],(val){f[x]+v[x],f[x]+v[x],0,g[x].top()});
}
int main(){
//	freopen("test.in","r",stdin);
	n=io,m=io;char ss[2];
	for(ll i=1;i<=n;i++)v[i]=io;
	for(ll i=1,u,v;i<n;i++)
		u=io,v=io,add(u,v);
	dfs1(1),dfs2(1,1);
	sort(Top.begin(),Top.end(),cmp);
	for(vector<int>::iterator i=Top.begin();i!=Top.end();i++){
		build(root[*i],1,chain[*i].size(),*i);
		if(fa[*i]){
			f[fa[*i]]+=s[root[*i]].v.f();
			g[fa[*i]].push(s[root[*i]].v.g());
		}
	}
	for(ll x,y;m--;){
		scanf("%s", ss);x=io;
		if(ss[0]=='M')y=read(),change(x,y);
		else printf("%lld\n", query(root[top[x]],idx[x],chain[top[x]].size()).g());
	}
	return 0;
}
