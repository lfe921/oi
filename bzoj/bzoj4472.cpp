#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define maxn 100005
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,tot,head[maxn],val[maxn],limit[maxn],x,y;
struct edge{
	int t,nxt;
}e[maxn<<1];
void add(int u,int v){
	e[++tot]=(edge){v,head[u]};
	head[u]=tot;
}
int dp[maxn];
bool cmp(int a,int b){
	return dp[a]>dp[b];
}
bool weiyi[maxn];
void dfs(int x,int pa){
	dp[x]=val[x];
	int hd=0,tl=0,q[maxn];
	for(int i=head[x];i;i=e[i].nxt){
		if(e[i].t==pa)continue;
		dfs(e[i].t,x);q[++tl]=e[i].t;
	}
	sort(q+1,q+1+tl,cmp);
//	cout<<"    "<<x<<" "<<dp[x]<<": ";for(int i=1;i<=tl;i++)cout<<q[i]<<":"<<dp[q[i]]<<" ";cout<<endl;
	//for(;hd<limit[x]-1&&hd<tl&&dp[q[hd+1]]>=0;hd++)
	while(hd<min(limit[x]-1,tl)&&(dp[q[hd+1]]>=0))
		hd++,dp[x]+=dp[q[hd]],weiyi[x]|=weiyi[q[hd]];
	if((hd<tl&&hd>0&&dp[q[hd]]==dp[q[hd+1]])||(hd>0&&dp[q[hd]]==0))
		weiyi[x]=1;
//	cout<<"  "<<x<<" "<<dp[x]<<endl;
}
int main(){
	n=read();
	rep(i,2,n)val[i]=read();
	rep(i,2,n)limit[i]=read();
	limit[1]=2147483647;
	rep(i,1,n-1){
		x=read(),y=read();
		add(x,y),add(y,x);
	}
//	cout<<endl;
//	for(int i=head[1];i;i=e[i].nxt)cout<<e[i].t<<" ";cout<<endl; 
//	cout<<endl;
	dfs(1,0);
	printf("%d\n", dp[1]);
	if(weiyi[1])printf("solution is not unique\n");
	else printf("solution is unique\n");
	return 0;
}
/*
9
-3 -4 2 4 -2 3 4 6
4 4 2 2 2 2 2 2 
1 2
1 3
1 4
2 5
2 6
3 7 
4 8 
4 9
*/ 
