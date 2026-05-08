#include<bits/stdc++.h>
#define maxn 6005
using namespace std;
inline int read(){
	int x=0,f=1;  char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
	while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int n,a[maxn],tot,head[maxn],f[maxn][2];
struct edge {
	int t,nxt;
} e[maxn*4];
void add(int u,int v) {
	e[++tot].nxt=head[u];
	e[tot].t=v;
	head[u]=tot;
}
void dfs(int now,int pa){
	for(int i=head[now];i;i=e[i].nxt){
		if(e[i].t!=pa){
			dfs(e[i].t,now);
			f[now][1]+=f[e[i].t][0];
			f[now][0]+=max(f[e[i].t][0],f[e[i].t][1]);
		}
	}
	f[now][1]+=a[now];
}
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add(u,v);add(v,u);
	}
	dfs(1,0);
	printf("%d\n", max(f[1][0],f[1][1]));
	return 0;
}
