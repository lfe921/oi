#include<bits/stdc++.h>
#define ll long long
#define mod 10000007
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll mp[60][60],ans=1,tmp;
int mx[60],top;
void init(ll n){for(;n;n>>=1)mx[++top]=n&1;}
ll dfs(int now,int left,bool ck){
	if(left>now)return 0;
	if(now==0){if(left==0)return 1;return 0;}
	if(!ck&&~mp[now][left])return mp[now][left];
	ll ret=0;ret+=dfs(now-1,left,ck&&(!mx[now]));
	if(ck?mx[now]:1)ret+=dfs(now-1,left-1,ck);
	return mp[now][left]=ret;
}
ll Q_P(ll x,ll y){
	ll ret=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)ret=ret*x%mod;
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	ll n=read();init(n);
	memset(mp,-1,sizeof(mp));
	for(int i=1;i<=top;i++){
		tmp=dfs(top,i,1);
		if(tmp)ans=ans*Q_P(i,tmp)%mod;
	}
	printf("%lld\n", ans);
	return 0;
}
