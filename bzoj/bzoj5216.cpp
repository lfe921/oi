#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,Q,l,r,tmp[205],top,fa[105];
struct edge{
	int u,v,w;
}e[100005];
struct seg_tree{
	int sum,a[105];
	seg_tree() {sum=0;memset(a,0,sizeof(a));}
}s[400005];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
seg_tree merge(seg_tree ls,seg_tree rs){
	int ln=0,rn=0,num=0;top=0;seg_tree id;
	for(;ls.a[ln]&&rs.a[rn];){
		if(e[ls.a[ln]].w<e[rs.a[rn]].w)tmp[++top]=ls.a[ln++];
		else tmp[++top]=rs.a[rn++];
	}
	for(;ls.a[ln];ln++)tmp[++top]=ls.a[ln];
	for(;rs.a[rn];rn++)tmp[++top]=rs.a[rn];
	for(int i=1;i<=n;i++)fa[i]=i;
	for(int i=1;i<=top;i++){
		if(find(e[tmp[i]].u)!=find(e[tmp[i]].v)){
			fa[fa[e[tmp[i]].u]]=fa[e[tmp[i]].v];
			id.sum+=e[tmp[i]].w,id.a[num++]=tmp[i];
		}
	}
	return id;
}
void build(int id,int l,int r){
	if(l==r){
		s[id].sum=e[l].w,s[id].a[0]=l;
		return;
	}
	int mid=(l+r)>>1,lid=id<<1,rid=lid|1;
	build(lid,l,mid);
	build(rid,mid+1,r);
	s[id]=merge(s[lid],s[rid]);
}
seg_tree query(int id,int l,int r,int ql,int qr){
	if(l==ql&&r==qr)return s[id];int mid=(l+r)>>1;
	if(mid>=qr)return query(id<<1,l,mid,ql,qr);else
	if(mid<ql)return query(id<<1|1,mid+1,r,ql,qr);else
	return merge(query(id<<1,l,mid,ql,mid),query(id<<1|1,mid+1,r,mid+1,qr));
}
int main(){
	n=read(),m=read(),Q=read();
	for(int i=1;i<=m;i++)
		e[i].u=read(),e[i].v=read(),e[i].w=read();
	for(build(1,1,m);Q--;){
		l=read(),r=read();
		printf("%d\n", query(1,1,m,l,r).sum);
	}
	return 0;
}
