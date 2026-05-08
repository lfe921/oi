#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define maxn 200005
using namespace std;
fastread
int fa[maxn],val[maxn],son[maxn][2];
int n,m,tmp,ck,tmp2,root,tot,siz[maxn];
bool is_root[maxn];
void update(int x){
	siz[x]=siz[son[x][0]]+siz[son[x][1]]+1;
}
void rotate(int x,bool flag){
	int pa=fa[x];
	son[pa][!flag]=son[x][flag];
	if(son[x][flag])
		fa[son[x][flag]]=pa;
	if(fa[pa]&&son[fa[pa]][son[fa[pa]][1]==pa]==pa)
		son[fa[pa]][son[fa[pa]][1]==pa]=x;
	fa[x]=fa[pa];
	son[x][flag]=pa;
	fa[pa]=x;
	if(is_root[pa])
		is_root[pa]=0,is_root[x]=1;
	update(pa);
	update(x);
}
void splay(int x){
	if(!x||is_root[x])return;
	int y=fa[x];
	while(!is_root[x]){
		y=fa[x];
		if(is_root[y])rotate(x,son[y][0]==x);
		else {
			if((son[y][0]==x)==(son[fa[y]][0]==y))
				rotate(y,son[fa[y]][0]==y);
			else {
				rotate(x,son[y][0]==x);
				y=fa[x];
			}
			rotate(x,son[y][0]==x);
		}
	}
	update(x);
}
void access(int x){
	int y;
	splay(x);
	while(fa[x]){
		y=fa[x];
		splay(y);
		if(son[y][1])is_root[son[y][1]]=1;
		is_root[x]=0;
		son[y][1]=x;
		splay(x);
	}
	if(son[x][1]){
		is_root[son[x][1]]=1;
		son[x][1]=0;
	}
}
/*void Access(int x){
    for(int t=0;x;Splay(x),c[x][1]=t,t=x,x=f[x]);
}*/
int findroot(int x){
	access(x);
	splay(x);
	while(son[x][0])x=son[x][0];
	return x;
}
void cut(int x){
	access(x);
	splay(x);
	fa[son[x][0]]=0;
	if(son[x][0])is_root[son[x][0]]=1;
	son[x][0]=0;
}
void link(int x,int y){
	access(x);
	splay(x);
	access(y);
	splay(y);
	son[y][1]=x;
	fa[x]=y;
	is_root[x]=0;
}
int calc(int x){
	access(x);
	splay(x);
	return siz[son[x][0]]+1;
}
int main(){
	n=read();
	rep(i,1,n){
		tmp=read();
		fa[i]=(i+tmp<=n?i+tmp:0);
		son[i][0]=son[i][1]=0;
		siz[i]=is_root[i]=1;
	}
	m=read();
	rep(i,1,m){
		ck=read(),tmp=read()+1;
		if(ck==1)printf("%d\n", calc(tmp));
		else {
			tmp2=read();
			cut(tmp);
			if(tmp+tmp2<=n)link(tmp,tmp+tmp2);
		}
	}
	return 0;
}
