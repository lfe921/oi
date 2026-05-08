#include<bits/stdc++.h>
#define inf -1000000000
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int mov[5][2]={{0,0},{-1,0},{1,0},{0,-1},{0,1}};
int n,m,stx,sty,K,ans,f[2][205][205],p[205],q[205];
char a[205][205];
void dfs(int now,int x,int y,int d,int mx){
	int l=1,r=0,cnt=1;
	while(x>=1&&x<=n&&y>=1&&y<=m){
		if(a[x][y]=='x')l=1,r=0;
		for(;l<=r&&cnt-p[l]>mx;l++);
		for(;l<=r&&q[r]<f[now^1][x][y]-cnt;r--);
		q[++r]=f[now^1][x][y]-cnt;p[r]=cnt;
		f[now][x][y]=l>r?inf:q[l]+cnt;
		ans=max(ans,f[now][x][y]),cnt++;
		x+=mov[d][0],y+=mov[d][1];
	}
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),m=read(),stx=read(),sty=read(),K=read();
	for(int i=1;i<=n;i++)scanf("%s", a[i]+1);
	for(int i=0;i<=1;i++)for(int j=0;j<=200;j++)
		for(int p=0;p<=200;p++)f[i][j][p]=inf;
	f[0][stx][sty]=0;int now=1;
	for(int i=1,l,r,direc,mx;i<=K;i++,now^=1){
		l=read(),r=read(),direc=read(),mx=r-l+1;
		if(direc==1)for(int j=1;j<=m;j++)dfs(now,n,j,direc,mx);else
		if(direc==2)for(int j=1;j<=m;j++)dfs(now,1,j,direc,mx);else
		if(direc==3)for(int j=1;j<=n;j++)dfs(now,j,m,direc,mx);else
		if(direc==4)for(int j=1;j<=n;j++)dfs(now,j,1,direc,mx);else
		puts("Wxh is so gay that even vanilla wants to gay him !");
	}
	printf("%d\n", ans);
	return 0;
}
