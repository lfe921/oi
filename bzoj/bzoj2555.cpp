#include<bits/stdc++.h>
using namespace std;
template<typename T> inline void read(T &x){
	x=0;bool f=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())f|=ch=='-';
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1LL)+(x<<3LL)+ch-'0';
	x=f?-x:x;
}
int Q,n,mask;
char S[6000005];
struct LCT{
	struct Lct{
		int fa,ch[2],tag,v;
		bool rev;
	}t[1200005];
	bool isroot(int x){return t[t[x].fa].ch[0]!=x&&t[t[x].fa].ch[1]!=x;}
	void rotate(int x){
		int y=t[x].fa,z=t[y].fa,f=t[y].ch[1]==x;
		t[x].fa=z;if(!isroot(y))t[z].ch[t[z].ch[1]==y]=x;
		t[y].fa=x;t[y].ch[f]=t[x].ch[f^1],t[x].ch[f^1]=y;
		t[t[y].ch[f]].fa=y;
	}
	void addval(int x,int v){if(x)t[x].v+=v,t[x].tag+=v;}
	void pushdown(int x){
		if(t[x].rev){
			t[t[x].ch[0]].rev^=1,swap(t[t[x].ch[0]].ch[0],t[t[x].ch[0]].ch[1]);
			t[t[x].ch[1]].rev^=1,swap(t[t[x].ch[1]].ch[0],t[t[x].ch[1]].ch[1]);
			t[x].rev=0;
		}
		if(t[x].tag){
			addval(t[x].ch[0],t[x].tag);
			addval(t[x].ch[1],t[x].tag);
			t[x].tag=0;
		}
	}
	int stk[1200005],top;
	void Pushdown(int x){
		for(stk[top=1]=x;!isroot(x);x=t[x].fa)stk[++top]=t[x].fa;
		for(;top;top--)pushdown(stk[top]);
	}
	void splay(int x){
		for(Pushdown(x);!isroot(x);rotate(x)){
			int y=t[x].fa,z=t[y].fa;
			if(!isroot(y))((t[y].ch[0]^x)^(t[z].ch[0]^y))?rotate(x):rotate(y);
		}
	}
	void access(int x){for(int y=0;x;y=x,x=t[x].fa)splay(x),t[x].ch[1]=y;}
	void makeroot(int x){access(x),splay(x),swap(t[x].ch[0],t[x].ch[1]),t[x].rev^=1;}
	void link(int fa,int x){t[x].fa=fa,access(fa),splay(fa),addval(fa,t[x].v);}
	void cut(int x){access(x),splay(x);addval(t[x].ch[0],-t[x].v);t[t[x].ch[0]].fa=0,t[x].ch[0]=0;}
	void split(int x,int y){makeroot(x),access(y),splay(y);}
	int findroot(int x){access(x),splay(x);while(t[x].ch[0])x=t[x].ch[0];return x;}
}lct;
struct sam{
	int lst,tot;
	int fa[1200005],ch[1200005][26],mx[1200005];
	sam() {lst=tot=1;}
	void extend(int x){
		int p=lst,np=lst=++tot;
		mx[np]=mx[p]+1,lct.t[np].v=1;
		for(;p&&!ch[p][x];p=fa[p])ch[p][x]=np;
		if(!p){fa[np]=1,lct.link(1,np);return;}
		int q=ch[p][x];
		if(mx[q]==mx[p]+1)fa[np]=q,lct.link(q,np);
		else {
			int nq=++tot;mx[nq]=mx[p]+1;
			fa[nq]=fa[q],lct.link(fa[q],nq);
			lct.cut(q),fa[q]=fa[np]=nq;
			lct.link(nq,q),lct.link(nq,np);
			memcpy(ch[nq],ch[q],sizeof(ch[q]));
			for(;p&&ch[p][x]==q;p=fa[p])ch[p][x]=nq;
		}
	}
}ldy;
void getstr(int f){
	scanf("%s", S),n=strlen(S);
	for(int i=0;i<n;i++)
		f=(f*131+i)%n,swap(S[i],S[f]);
}
int main(){
	read(Q),scanf("%s", S+1),n=strlen(S+1);
	for(int i=1;i<=n;i++)ldy.extend(S[i]-'A');
	for(char C[10];Q--;){
		scanf("%s", C),getstr(mask);
		if(C[0]=='Q'){
			int now=1;
			for(int i=0;i<n;i++)now=ldy.ch[now][S[i]-'A'];
			if(!now){puts("0");continue;}
			lct.splay(now);
			printf("%d\n", lct.t[now].v),mask^=lct.t[now].v;
		}
		else for(int i=0;i<n;i++)ldy.extend(S[i]-'A');
	}
	return 0;
}
