#include<bits/stdc++.h>
#include<queue>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define maxn 500005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,a,b,p[maxn],q[maxn],o[maxn],d1[maxn],d2[maxn],d3[maxn];
bool vis[maxn];
struct edge{
	int f,t,nxt;
}e[maxn*2];
int head[maxn],tot;
void add(int u,int v){
	e[++tot].nxt=head[u];
	e[tot].f=u;e[tot].t=v;
	head[u]=tot;
}
queue<int> q1;
void spfa1(){
	memset(vis,0,sizeof(vis));
	memset(d1,0x3f,sizeof(d1));
	q1.push(n);vis[n]=1;d1[n]=0;
	while(!q1.empty()){
		int hd=q1.front();q1.pop();vis[hd]=0;
		for(int i=head[hd];i;i=e[i].nxt){
			if(d1[e[i].t]>d1[hd]+p[i]){
				d1[e[i].t]=d1[hd]+p[i];
				if(!vis[e[i].t])q1.push(e[i].t),vis[e[i].t]=1;
			}
		}		
	}
}
queue<int> q2;
void spfa2(){
	memset(vis,0,sizeof(vis));
	memset(d2,0x3f,sizeof(d2));
	q2.push(n);vis[n]=1;d2[n]=0;
	while(!q2.empty()){
		int hd=q2.front();q2.pop();vis[hd]=0;
		for(int i=head[hd];i;i=e[i].nxt){
			if(d2[e[i].t]>d2[hd]+q[i]){
				d2[e[i].t]=d2[hd]+q[i];
				if(!vis[e[i].t])q2.push(e[i].t),vis[e[i].t]=1;
			}
		}		
	}
}
queue<int> q3;
void spfa3(){
	memset(vis,0,sizeof(vis));
	memset(d3,0x3f,sizeof(d3));
	q3.push(n);vis[n]=1;d3[n]=0;
	while(!q3.empty()){
		int hd=q3.front();q3.pop();vis[hd]=0;
		for(int i=head[hd];i;i=e[i].nxt){
			if(d3[e[i].t]>d3[hd]+o[i]){
				d3[e[i].t]=d3[hd]+o[i];
				if(!vis[e[i].t])q3.push(e[i].t),vis[e[i].t]=1;
			}
		}		
	}
}
int main(){
	n=read(),m=read();
	rep(i,1,m){
		a=read(),b=read(),p[i]=read(),q[i]=read();
		add(b,a);
	}
	spfa1();spfa2();
	rep(i,1,m)if(d1[e[i].f]+p[i]!=d1[e[i].t])o[i]++;
	rep(i,1,m)if(d2[e[i].f]+q[i]!=d2[e[i].t])o[i]++;
	spfa3();printf("%d\n", d3[1]);
	return 0;
}
