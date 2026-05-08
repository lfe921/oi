#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
const int _ = 300005;
int fa[_],son[_][2],siz[_],val[_],root;
int lpo[_],rpo[_],idx[_],sz;
void update(int x){
	siz[x]=siz[son[x][0]]+siz[son[x][1]]+rpo[x]-lpo[x]+1;
}
void rotate(int x){//f=0->×óÐý. 
	bool f=son[fa[x]][0]==x;
	int pa=fa[x];if(pa==root)root=x;
	son[pa][!f]=son[x][f],fa[son[x][f]]=pa;
	if(fa[pa])son[fa[pa]][son[fa[pa]][1]==pa]=x;
	fa[x]=fa[pa],fa[pa]=x,son[x][f]=pa;
	update(pa),update(x);
}
bool lor(int x){return son[fa[x]][0]==x;}//lson or rson. 
void splay(int x,int to){
	if(x==0)return;
	for(;fa[x]!=to;rotate(x)){
		if(fa[fa[x]]!=to)
			(lor(x)==lor(fa[x]))?rotate(fa[x]):rotate(x);
	}
}
#include<map>
map<int,int> mp;
void ins(int &id,int pre,int l,int r,int Id){
	if(l>r)return;
	if(!id){
		id=++sz,siz[id]=r-l+1,fa[id]=pre,idx[id]=Id;
		lpo[id]=l,rpo[id]=r;return;
	}
	if(r<lpo[id])ins(son[id][0],id,l,r,Id);
	else ins(son[id][1],id,l,r,Id);
	update(id);
}
void del(int id,int po){
	if(son[id][1]){
		int rs=son[id][1];
		for(;son[rs][0];rs=son[rs][0]);
		splay(rs,id);root=rs,fa[root]=0;
		if(son[id][0])son[rs][0]=son[id][0],fa[son[id][0]]=rs;
		update(rs);
	}
	else root=son[id][0],fa[root]=0;
	ins(root,0,lpo[id],po-1,lpo[id]),splay(sz,0);
	ins(root,0,po+1,rpo[id],po+1),splay(sz,0);
}
int findpo(int id,int po){
	if(po>=lpo[id]&&po<=rpo[id])return id;
	if(po<lpo[id])return findpo(son[id][0],po);
	else return findpo(son[id][1],po);
}
void modify(int id,int po,int Id){
	if(lpo[id]==rpo[id]){idx[id]=Id;return;}
	else del(id,po),ins(root,0,po,po,Id),splay(sz,0);
}
int getid(int id,int k){
	if(k>siz[son[id][0]]&&k<=siz[id]-siz[son[id][1]]){
		if(lpo[id]==rpo[id])return idx[id];
		return lpo[id]+k-siz[son[id][0]]-1;
	}
	if(k<=siz[son[id][0]])return getid(son[id][0],k);
	return getid(son[id][1],k-(siz[id]-siz[son[id][1]]));
}
int n,Q,mn,mx,ans;
int main(){
//	freopen("data.in","r",stdin);
	n=read(),Q=read(),mn=0,mx=n;
	ins(root,0,1,n,1);
	for(int op,x,y,z,w;Q--;printf("%d\n", ans)){
		op=read(),x=read()-ans;
		if(op==1){
			y=read()-ans,z=mp[x],z=z?z:x;
			w=findpo(root,z);splay(w,0);
			ans=siz[son[w][0]]+z-lpo[w]+1;
			modify(w,z,y),mp[x]=0,mp[y]=z;
		}
		else if(op==4)ans=getid(root,x);
		else {
			z=mp[x],z=z?z:x;
			w=findpo(root,z);splay(w,0);
			ans=siz[son[w][0]]+z-lpo[w]+1;
			del(w,z);mp[x]=y=(op==2?--mn:++mx);
			ins(root,0,y,y,x);splay(sz,0);
		}
	}
	return 0;
}
