#include<bits/stdc++.h>
#define _ 105
#define __ 305
#define lowbit(x) (x&(-x))
#define rep(i,x,y) for(int i=x;i<=y;i+=lowbit(i))
#define dep(i,x) for(int i=x;i;i-=lowbit(i))
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,clr[__][__];
struct two_wei_szsz{
	int c[__][__];
	void modify(int x,int y,int v){rep(i,x,n)rep(j,y,m)c[i][j]+=v;}
	int ask(int x,int y){int ret=0;dep(i,x)dep(j,y)ret+=c[i][j];return ret;}
}s[_];
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)
		clr[i][j]=read(),s[clr[i][j]].modify(i,j,1);
	for(int Q=read(),pd,a,b,c,d,col,ans;Q--;){
		pd=read();
		if(pd==1){
			a=read(),b=read(),col=read();
			s[clr[a][b]].modify(a,b,-1);
			s[col].modify(a,b,1);clr[a][b]=col;
		}
		else {
			a=read()-1,c=read(),b=read()-1,d=read(),col=read();
			ans=s[col].ask(a,b)+s[col].ask(c,d)-s[col].ask(c,b)-s[col].ask(a,d);
			printf("%d\n", ans);
		}
	}
	return 0;
}
/*
3 3
1 2 3
3 2 1
2 1 3
3
2 1 2 1 2 1
1 2 3 2
2 2 3 2 3 2
*/
