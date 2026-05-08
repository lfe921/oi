/*
先把坐标离散化. 
然后鸟来回飞就相当于一个维护集合大小，集合max，一个集合里的某个权值对一个数取max. 
拿个splay随便搞搞就可以了. 
*/
#include<bits/stdc++.h>
#define ll long long
#define _ 330010
#define m_p make_pair
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,tot,st[_],tp,rt[_],bel[_];
int fa[_],son[_][2],v[_],siz[_],v1[_],v2[_],ch1[_],ch2[_],mx[_];
map<pair<int,int>,int>mp;
inline void ud(int x) {
	if(!x)return;
	siz[x]=siz[son[x][0]]+siz[son[x][1]]+1;
	mx[x]=max(v[x],max(mx[son[x][0]],mx[son[x][1]]));
}
inline void toch1(int x,int y) {
	if(!x)return;
	v1[x]=max(v1[x],y);
	ch1[x]=max(ch1[x],y);
}
inline void toch2(int x,int y) {
	if(!x)return;
	v2[x]=max(v2[x],y);
	ch2[x]=max(ch2[x],y);
}
inline void pd(int x) {
	if(ch1[x]) {
		toch1(son[x][0],ch1[x]);
		toch1(son[x][1],ch1[x]);
		ch1[x]=0;
	}
	if(ch2[x]) {
		toch2(son[x][0],ch2[x]);
		toch2(son[x][1],ch2[x]);
		ch2[x]=0;
	}
}
inline void cot(int x,int y,bool z) {
	if(x)fa[x]=y;
	if(y)son[y][z]=x;
}
inline void rot(int x,bool z) {
	int xx=fa[x],xxx=fa[xx];
	cot(son[x][z],xx,z^1);
	cot(x,xxx,son[xxx][1]==xx);
	cot(xx,x,z);
	ud(xx);
}
inline void apd(int x) {
	for(int i=x; i; i=fa[i])st[++tp]=i;
	for(; tp; tp--)pd(st[tp]);
}
void splay(int x,int y,int I) {
	apd(x);
	int xx=fa[x],xxx=fa[xx];
	while(xx!=y) {
		if(xxx==y) {
			rot(x,son[xx][0]==x);
		} else {
			bool z=son[xxx][0]==xx;
			if(son[xx][z]==x) {
				rot(x,z^1);
				rot(x,z);
			} else {
				rot(xx,z);
				rot(x,z);
			}
		}
		xx=fa[x],xxx=fa[xx];
	}
	ud(x);
	if(!y)rt[I]=x;
}
void del(int x) {
	splay(x,0,bel[x]);
	if(!son[x][0]) {
		rt[bel[x]]=son[x][1];
		fa[rt[bel[x]]]=0;
	} else {
		int t=son[x][0];
		while(son[t][1]) {
			t=son[t][1];
		}
		splay(t,x,bel[x]);
		cot(son[x][1],t,1);
		fa[t]=0;
		rt[bel[x]]=t;
		ud(t);
	}
	son[x][0]=son[x][1]=0;
	ud(x);
}
void ins(int x,int y) {
	bel[x]=y;
	toch1(rt[bel[x]],v[x]);
	toch2(rt[bel[x]],siz[rt[bel[x]]]);
	v1[x]=max(v1[x],mx[rt[bel[x]]]);
	v2[x]=max(v2[x],siz[rt[bel[x]]]);
	cot(rt[bel[x]],x,0);
	rt[bel[x]]=x;
	ud(x);
}
int main() {
	n=read();int a,x,y,z;
	for(int i=1; i<=n; i++) {
		v[i]=read(),x=read(),y=read();
		z=mp[m_p(x,y)];
		if(!z)z=mp[m_p(x,y)]=++tot;
		ins(i,z);
	}
	for(m=read();m;m--) {
		a=read(),x=read(),y=read();
		z=mp[m_p(x,y)];
		if(!z)z=mp[m_p(x,y)]=++tot;
		del(a);ins(a,z);
	}
	for(int i=1; i<=n; i++) {
		splay(i,0,bel[i]);
		printf("%lld\n", (ll)v1[i]*v2[i]);
	}
	return 0;
}
/*
5
1 1 1
3 1 2
4 4 4
2 0 1
2 2 3
5
1 1 2
2 4 4
2 4 3
3 0 1
5 0 1
*/
