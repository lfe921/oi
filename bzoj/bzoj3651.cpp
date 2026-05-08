#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void write(int x){if(x>9)write(x/10);putchar(x%10+'0');}
inline void print(int x){if(x<0)x=-x,putchar('-');write(x),putchar('\n');} 
inline int min(const int &a,const int &b){return a<b?a:b;}
inline int max(const int &a,const int &b){return a>b?a:b;}
inline bool chkmn(int &a,int b){return a<b?(a=b,1):0;}
inline bool chkmx(int &a,int b){return a>b?(a=b,1):0;}
inline void swp(int &a,int &b){a^=b^=a^=b;}
#define pii pair<int,int>
#define MP make_pair
#include<map>
map<pii,int> mp;
namespace LCT{
	const int maxn=8005;
	struct Lct{
		int fa[maxn],ch[maxn][2],deg[maxn];
		bool rev[maxn];int stk[maxn];
		bool isroot(int x){return ch[fa[x]][0]!=x&&ch[fa[x]][1]!=x;}
		void REV(int x){if(x)swp(ch[x][0],ch[x][1]),rev[x]^=1;}
		void rotate(int x){
			int y=fa[x],z=fa[y],op=(ch[y][0]==x);
			if(!isroot(y))ch[z][0]==y?ch[z][0]=x:ch[z][1]=x;
			fa[y]=x,fa[x]=z,fa[ch[x][op]]=y;
			ch[y][op^1]=ch[x][op],ch[x][op]=y;
		}
		void splay(int x){
			int top=1,y,z;stk[1]=x;
			for(int i=x;!isroot(i);i=fa[i])stk[++top]=fa[i];
			for(int i=top;i;i--)if(rev[stk[i]])
				REV(ch[stk[i]][0]),REV(ch[stk[i]][1]),rev[stk[i]]=0;
			for(y=fa[x],z=fa[y];!isroot(x);rotate(x),y=fa[x],z=fa[y])
				if(!isroot(y))((ch[y][0]==x)^(ch[z][0]==y))?rotate(x):rotate(y);
		}
		void access(int x){for(int y=0;x;y=x,x=fa[x])splay(x),ch[x][1]=y;}
		void makeroot(int x){access(x),splay(x);}
		void Link(int x,int y){makeroot(x),REV(x),fa[x]=y,access(x);}
		void Cut(int x,int y){makeroot(x),REV(x),makeroot(y);ch[y][0]=fa[ch[y][0]]=0;}
		void link(int x,int y){deg[x]++,deg[y]++,Link(x,y);}
		void cut(int x,int y){deg[x]--,deg[y]--,Cut(x,y);}
		int getroot(int x){makeroot(x);while(ch[x][0])x=ch[x][0];return x;}
		bool ard_linked(int x,int y){return getroot(x)==getroot(y);}
	}t[105];
}
using namespace LCT;
int n,m,cnum,T;
int main(){
	n=read(),m=read(),cnum=read(),T=read();
	for(int i=1,u,v,w;i<=m;i++){
		u=read(),v=read(),w=read();
		mp[MP(min(u,v),max(u,v))]=w;
		t[w].link(u,v);
	}
	for(int u,v,w;T--;){
		u=read(),v=read(),w=read();
		if(!mp[MP(min(u,v),max(u,v))])puts("No such cable.");else
		if(mp[MP(min(u,v),max(u,v))]==w)puts("Already owned.");else
		if(t[w].deg[u]==2||t[w].deg[v]==2)puts("Forbidden: monopoly.");else
		if(t[w].ard_linked(u,v))puts("Forbidden: redundant.");else
		{
			puts("Sold.");int _w=mp[MP(min(u,v),max(u,v))];
			t[_w].cut(u,v),t[w].link(u,v),mp[MP(min(u,v),max(u,v))]=w;
		}
	}
	return 0;
}
