#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int Fa[100005],Top[100005],num;
const int Mx=1000000000;
int n,m,Q,a[80005],head[80005],eot;
struct edge{
	int t,nxt;
}e[320005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int root[80005],sz;
struct JZM_tree{
	int ls,rs,siz;
}t[20000005];
void insert(int &id,int pre,int l,int r,int po){
	id=++sz;t[id].siz=t[pre].siz+1;if(l==r)return;int mid=(l+r)>>1;
	if(mid>=po)t[id].rs=t[pre].rs,insert(t[id].ls,t[pre].ls,l,mid,po);
	else t[id].ls=t[pre].ls,insert(t[id].rs,t[pre].rs,mid+1,r,po);
}
int query(int id1,int id2,int id3,int id4,int l,int r,int po){
	if(r==po)return t[id1].siz+t[id2].siz-t[id3].siz-t[id4].siz;int mid=(l+r)>>1;
	if(mid>=po)return query(t[id1].ls,t[id2].ls,t[id3].ls,t[id4].ls,l,mid,po);else
	return t[t[id1].ls].siz+t[t[id2].ls].siz-t[t[id3].ls].siz-t[t[id4].ls].siz+query(t[id1].rs,t[id2].rs,t[id3].rs,t[id4].rs,mid+1,r,po);
}
int fa[80005][20],dep[80005],siz[80005];
void dfs(int x,int pa,int bl){
	insert(root[x],root[pa],1,Mx,a[x]);
	fa[x][0]=pa,dep[x]=dep[pa]+1,siz[x]=1,Fa[x]=bl;
	for(int i=1;i<=17;i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=pa)dfs(e[i].t,x,bl),siz[x]+=siz[e[i].t];
}
int lca(int u,int v){
	if(dep[u]<dep[v])u^=v^=u^=v;
	if(dep[u]>dep[v])for(int i=17;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=17;i>=0;i--)if(fa[u][i]!=fa[v][i])
		u=fa[u][i],v=fa[v][i];return fa[u][0];
}
char C;void Get(){C=getchar();while(C!='Q'&&C!='L')C=getchar();}
int main(){
	read(),n=read(),m=read(),Q=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,u,v;i<=m;i++)
		u=read(),v=read(),add(u,v);
	for(int i=1;i<=n;i++)
		if(!dep[i])Top[++num]=i,dfs(i,0,num);
	for(int x,y,k,z,ans=0;Q--;){
		Get(),x=read()^ans,y=read()^ans;
		if(C=='L'){
			if(siz[Top[Fa[x]]]>siz[Top[Fa[y]]])x^=y^=x^=y;
			add(x,y),siz[Top[Fa[y]]]+=siz[Top[Fa[x]]],dfs(x,y,Fa[y]);
		}
		else {
			k=read()^ans,z=lca(x,y);int l=1,r=Mx;
			for(int mid=(l+r)>>1;l<=r;mid=(l+r)>>1)
				query(root[x],root[y],root[z],root[fa[z][0]],1,Mx,mid)>=k?ans=mid,r=mid-1:l=mid+1;
			printf("%d\n", ans);
		}
	}
	return 0;
}
