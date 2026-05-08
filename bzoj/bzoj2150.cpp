/*
裸的有向无环图最小不相交路径覆盖，直接拆点，然后原图点数-最大匹配就可以. 
*/
#include<bits/stdc++.h>
#define _ 55
#define __ 2505
#define mst(a) memset(a,0,sizeof(a))
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
inline void write(int x){if(x>=10)write(x/10);putchar(x%10+'0');}
inline int print(int x){write(x);puts("");}
int n,m,r,c,mov[4][2],a[_][_],ans;
int id[_][_],DFS_clock,ed[__][__];
char s[_];
void init(){
	n=read(),m=read(),r=read(),c=read();
	for(int i=1,j;i<=n;i++){
		for(scanf("%s", s),j=0;j<m;j++){
			if(s[j]=='.')a[i][j+1]=1,id[i][j+1]=++DFS_clock;
			else a[i][j+1]=0;
		}
	}
	mov[0][0]=r,mov[0][1]=c,mov[1][0]=r,mov[1][1]=-c;
	mov[2][0]=c,mov[2][1]=r,mov[3][0]=c,mov[3][1]=-r;
}
bool check(int x,int y,int p){
	if(x+mov[p][0]<1||x+mov[p][0]>n)return 0;
	if(y+mov[p][1]<1||y+mov[p][1]>m)return 0;
	return a[x+mov[p][0]][y+mov[p][1]];
}
bool vis[__];int to[__];
bool find(int x){
	for(int i=1;i<=DFS_clock;i++){
		if(!ed[x][i]||vis[i])continue;
		vis[i]=1;
		if(!to[i]||find(to[i]))
			{to[i]=x;return 1;}
	}
	return 0;
}
int main(){
	init();
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			if(a[i][j])for(int p=0;p<4;p++)if(check(i,j,p))
				ed[id[i][j]][id[i+mov[p][0]][j+mov[p][1]]]=1;
		}
	}
	for(int i=1;i<=DFS_clock;i++,mst(vis))if(find(i))ans++;
	return print(DFS_clock-ans),0;
}
