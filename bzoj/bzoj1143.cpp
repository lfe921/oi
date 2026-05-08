#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,x,y,edge[105][105],match[205],ans;
bool vis[205];
bool matching(int x){
	rep(i,1,n)if(!vis[i]&&edge[x][i]){
		vis[i]=1;
		if(!match[i]||matching(match[i])){
			match[i]=x;
			return 1;
		}
	}
	return 0;
}
int main(){
	n=read(),m=read();
	rep(i,1,m){
		x=read(),y=read();
		edge[x][y]=1;
	}
	rep(mid,1,n)rep(i,1,n)rep(j,1,n)
		edge[i][j]|=(edge[i][mid]&edge[mid][j]);
	rep(i,1,n){
		memset(vis,0,sizeof(vis));
		if(matching(i))ans++;
	}
	printf("%d\n", n-ans);
	return 0;
}
