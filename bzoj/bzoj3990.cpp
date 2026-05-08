#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void swp(int &x,int &y){x^=y^=x^=y;}
int n,a[10005];
ll fac[15]={1,1,2,6,24,120,720,5040,40320,362880,3628800,39916800,479001600},ans;
void dfs(int dep,int free){
	if(dep)for(int i=1;i<=(1<<(n-dep));i++){
		if(a[(i-1)*(1<<dep)+1]+(1<<(dep-1))!=a[(i-1)*(1<<dep)+(1<<(dep-1))+1])return;
	}
	if(dep==n){ans+=fac[free];return;}
	dfs(dep+1,free);int tmp[5]={0},top=0;
	for(int i=1;i<=(1<<(n-dep));i+=2){
		if(a[(i-1)*(1<<dep)+1]+(1<<dep)!=a[i*(1<<dep)+1]){
			if(top==4)return;tmp[++top]=i-1,tmp[++top]=i;
		}
	}
	if(!top)return;//不用再交换了. 
	for(int i=1,st1,st2;i<top;i++)for(int j=i+1;j<=top;j++){
		st1=tmp[i]*(1<<dep),st2=tmp[j]*(1<<dep);
		for(int p=1;p<=(1<<dep);p++)swp(a[st1+p],a[st2+p]);
		dfs(dep+1,free+1);
		for(int p=1;p<=(1<<dep);p++)swp(a[st1+p],a[st2+p]);
	}
}
int main(){
	n=read();
	for(int i=1;i<=(1<<n);i++)a[i]=read();
	dfs(0,0);
	printf("%lld\n", ans);
	return 0;
}
