#include<bits/stdc++.h>
#define int unsigned
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,k,a[100005],head[100005],eot;
struct edge{
	int t,nxt;
}e[200005];
void add(int u,int v){
	e[++eot]=(edge){v,head[u]};head[u]=eot;
	e[++eot]=(edge){u,head[v]};head[v]=eot;
}
int fa[100005],son[100005],dep[100005];
int dfs1(int x){
	int siz=1,mx=0;dep[x]=dep[fa[x]]+1;
	for(int i=head[x],Siz;i;i=e[i].nxt){
		if(e[i].t==fa[x])continue;
		fa[e[i].t]=x,Siz=dfs1(e[i].t),siz+=Siz;
		if(Siz>mx)mx=Siz,son[x]=e[i].t;
	}
	return siz;
}
int top[100005],in[100005],idx,Id[100005];
void dfs2(int x,int Top){
	top[x]=Top,in[x]=++idx,Id[idx]=x;if(son[x])dfs2(son[x],Top);
	for(int i=head[x];i;i=e[i].nxt)
		if(e[i].t!=fa[x]&&e[i].t!=son[x])dfs2(e[i].t,e[i].t);
}
struct seg_tree{
	int bit;bool vl[400005][2],vr[400005][2];
	#define lid id<<1
	#define rid lid|1
	void update(int id){
		vl[id][0]=vl[rid][vl[lid][0]],vl[id][1]=vl[rid][vl[lid][1]];
		vr[id][0]=vr[lid][vr[rid][0]],vr[id][1]=vr[lid][vr[rid][1]];
	}
	void build(int id,int l,int r){
		if(l==r){
			vl[id][1]=vr[id][1]=((a[Id[l]]&(1<<bit))?0:1);
			vl[id][0]=vr[id][0]=1;return;
		}
		int mid=(l+r)>>1;build(lid,l,mid);
		build(rid,mid+1,r);update(id);
	}
	void modify(int id,int l,int r,int po,bool v){
		if(l==r){vl[id][1]=vr[id][1]=!v;return;}
		int mid=(l+r)>>1;if(mid>=po)modify(lid,l,mid,po,v);
		else modify(rid,mid+1,r,po,v);update(id);
	}
	bool queryl(int id,int l,int r,int ql,int qr,bool v){
		if(l==ql&&r==qr)return vl[id][v];int mid=(l+r)>>1;
		if(mid>=qr)return queryl(lid,l,mid,ql,qr,v);else
		if(mid<ql)return queryl(rid,mid+1,r,ql,qr,v);else
		return queryl(rid,mid+1,r,mid+1,qr,queryl(lid,l,mid,ql,mid,v));
	}
	bool queryr(int id,int l,int r,int ql,int qr,bool v){
		if(l==ql&&r==qr)return vr[id][v];int mid=(l+r)>>1;
		if(mid>=qr)return queryr(lid,l,mid,ql,qr,v);else
		if(mid<ql)return queryr(rid,mid+1,r,ql,qr,v);else
		return queryr(lid,l,mid,ql,mid,queryr(rid,mid+1,r,mid+1,qr,v));
	}
}s[32];
int stk[100005],stktop;
signed main(){
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1,u,v;i<n;i++)u=read(),v=read(),add(u,v);
	dfs1(1),dfs2(1,1);char S[10];
	for(int i=0;i<k;i++)s[i].bit=i,s[i].build(1,1,idx);
	for(int x,y,ans;m--;){
		scanf("%s", S),x=read(),y=read();
		if(S[0]=='R'){
			a[x]=y;for(int i=0;i<k;i++)
				s[i].modify(1,1,idx,in[x],(y&(1<<i))?1:0);
		}
		else {
			for(ans=0,stktop=0;top[x]!=top[y];){
				if(dep[top[x]]>=dep[top[y]]){
					for(int i=0;i<k;i++)
						ans=ans-(ans&(1<<i))+(s[i].queryr(1,1,idx,in[top[x]],in[x],(ans&(1<<i))?1:0)<<i);
					x=fa[top[x]];
				}
				else stk[++stktop]=y,y=fa[top[y]];
			}
			if(dep[x]>dep[y])for(int i=0;i<k;i++)
				ans=ans-(ans&(1<<i))+(s[i].queryr(1,1,idx,in[y],in[x],(ans&(1<<i))?1:0)<<i);
			else for(int i=0;i<k;i++)
				ans=ans-(ans&(1<<i))+(s[i].queryl(1,1,idx,in[x],in[y],(ans&(1<<i))?1:0)<<i);
			for(int j=stktop;j>=1;j--)for(int i=0;i<k;i++)
				ans=ans-(ans&(1<<i))+(s[i].queryl(1,1,idx,in[top[stk[j]]],in[stk[j]],(ans&(1<<i))?1:0)<<i);
			printf("%u\n", ans);
		}
	}
	return 0;
}
