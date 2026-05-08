#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<algorithm>
#include<cmath>
#include<cstring>
using namespace std;
int T,n,m;
int cnt,ind,scc,top;
int last[1005],dfn[1005],low[1005],q[1005],belong[1005];
bool inq[1005];
struct edge {
	int to,next;
} e[20005];
//读入输出部分开始 
void write() {
	for(int i=1; i<=n; i++)
		if(belong[2*i]==belong[2*i-1]) {
			puts("BAD");
			return;
		}
	puts("GOOD");
}
inline int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
int get() {
	int x;char c=getchar();
	while(c!='m'&&c!='h')c=getchar();
	if(c=='m')x=read()*2;
	else x=read()*2-1;
	return x;
}
void add(int u,int v) {
	e[++cnt].to=v;
	e[cnt].next=last[u];
	last[u]=cnt;
}
void readd() {
	int x=get(),y=get(),xp,yp;
	if(x%2==0)xp=x--;
	else xp=x++;
	if(y%2==0)yp=y--;
	else yp=y++;
	add(xp,y);
	add(yp,x);
}
void init() {
	top=ind=cnt=scc=0;
	scanf("%d%d", &n, &m);
	for(int i=1; i<=2*n; i++)
		last[i]=dfn[i]=0;
	for(int i=1; i<=m; i++)readd();
}
//读入输出部分结束 
//tarjan 
void tarjan(int x) {
	low[x]=dfn[x]=++ind;
	inq[x]=1;
	q[++top]=x;
	for(int i=last[x]; i; i=e[i].next)
		if(!dfn[e[i].to]) {
			tarjan(e[i].to);
			low[x]=min(low[x],low[e[i].to]);
		} else if(inq[e[i].to])
			low[x]=min(low[x],dfn[e[i].to]);
	if(low[x]==dfn[x]) {
		scc++;
		int now=0;
		while(now!=x) {
			now=q[top--];
			belong[now]=scc;
			inq[now]=0;
		}
	}
}
int main() {
	scanf("%d", &T);
	while(T--) {
		init();
		for(int i=1; i<=2*n; i++)
			if(!dfn[i])tarjan(i);
		write();
	}
	return 0;
}
