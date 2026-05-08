//http://www.cnblogs.com/Artanis/p/3751644.html
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll l,r,f[60][3000];int K,top,lim[60];
ll predp(int n,int cost,bool ck){
	if(!n)return cost;
	if(!ck&&~f[n][cost])return f[n][cost];
	int mx=ck?lim[n]:K-1;ll ret=0;
	for(int i=0;i<=mx;i++)
		ret+=predp(n-1,cost+(ll)i*(n-1),ck&(i==mx));
	if(!ck)f[n][cost]=ret;
	return ret;
}
ll dp(int n,int cost,bool ck,int po){
	if(cost<0)return 0;if(!n)return cost;
	if(!ck&&~f[n][cost])return f[n][cost];
	int mx=ck?lim[n]:K-1;ll ret=0;
	for(int i=0;i<=mx;i++){
		if(n>=po)ret+=dp(n-1,cost+i,ck&(i==mx),po);
		else ret+=dp(n-1,cost-i,ck&(i==mx),po);
	}
	//	ret+=dp(n-1,cost+(po<=n?i:-i),ck&(i==mx),po);
	if(!ck)f[n][cost]=ret;
	return ret;
}
ll solve(ll n){
	for(top=0;n;n/=K)lim[++top]=n%K;
	memset(f,-1,sizeof(f));
	ll ret=predp(top,0,1);
	for(int i=2;i<=top;i++){
		memset(f,-1,sizeof(f));
		ret-=dp(top,0,1,i);
	}
	return ret;
}
int main(){
	l=read(),r=read(),K=read();
	printf("%lld\n", solve(r)-solve(l-1));
	return 0;
}
