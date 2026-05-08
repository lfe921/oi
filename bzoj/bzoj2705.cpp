#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll phi(ll x,int sqr){
	ll ans=x;
	for(int i=2;i<=sqr;i++)if(x%i==0){
		ans-=ans/i;while(x%i==0)x/=i;
	}
	return x==1?ans:ans-ans/x;
}
int main(){
	ll n=read(),ans=0;int m=sqrt(n);
	for(int i=1;i<=m;i++)if(n%i==0){
		ans+=(ll)i*phi(n/i,m);
		if(i*i<n)ans+=(ll)(n/i)*phi(i,m);
	}
	printf("%lld\n", ans);
	return 0;
}
//经验证,2147483647以内约数个数最多的是2095133040,约数个数为1600. 
/*
#include<bits/stdc++.h>
#define ll long long
int prime[15]= {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
ll n,res2,res1;//res1 数		res2  约数个数
void dfs(int now,int last,ll ans,ll y_ans) {	//now  当前prime数组的下标，
												//last （now-1）质因子的个数
	int i;										//ans   当前的数
	if(now==15)return;							//y_ans  当前数的约数的个数
	if(y_ans>res2 || (y_ans==res2&&ans<res1)) res1=ans,res2=y_ans;
	for(i=1,ans*=prime[now]; i<=last&&ans<=n; i++,ans*=prime[now])
		dfs(now+1,i,ans,y_ans*(i+1));
}
int main() {
	int t;scanf("%d",&t);while(t--) {
		res1=res2=1;
		scanf("%lld",&n);dfs(0,32,1,1);
		printf("%lld %lld\n",res1,res2);
	}
}
*/ 
