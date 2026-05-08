#include<bits/stdc++.h>
#define ll long long
#define wxh 1000000007
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
//--------big-int--------//
ll mul(ll x,ll y,ll mod){
	ll ret=0;x%=mod,y%=mod;
	for(;y;y>>=1LL){
		if(y&1){ret+=x;if(ret>=mod)ret-=mod;}
		x<<=1LL;if(x>=mod)x-=mod;
	}
	return ret;
}
ll Q_P(ll x,ll y,ll mod){
	ll ret=1;x%=mod;
	for(;y;y>>=1LL,x=mul(x,x,mod))
		if(y&1)ret=mul(ret,x,mod);
	return ret;
}
ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
//--------big-int--------//
namespace M_R{//Miller-Rabin
	const int pcnt=13;
	const int prime[14]={0,2,3,5,7,11,13,17,19,23,29,31,37,41};
	bool check(ll Prime,ll P,int times,ll n){
		ll p=Q_P(Prime,P,n);
		if(p==1)return 0;
		for(int i=0;i<times;i++){
			if(p==n-1||p==1)return 0;
			p=mul(p,p,n);
		}
		return 1;
	}
	bool mr(ll n){
		for(int i=1;i<=pcnt;i++){
			if(n==prime[i])return 1;
			if(n%prime[i]==0)return 0;
		}
		ll p=n-1;int times=0;
		for(;!(p&1);p>>=1)times++;
		for(int i=1;i<=pcnt;i++)
			if(check(prime[i],p,times,n))return 0;
		return 1;
	}
}
ll zyz[1000005];//质因子. 
int cnt;//质因子个数. 
priority_queue<ll> q;
void dfs(int step,ll aim,ll now){
//	cout<<"dfs_"<<step<<" "<<aim<<" "<<now<<endl;
	if(aim==1){
		if(now<q.top()){q.pop();q.push(now);}
		return;
	}
	if(step==cnt+1)return;
	dfs(step+1,aim,now);
	for(int i=1;aim>1;i++){
		if(aim%(zyz[step]-(i==1))==0){
			now*=zyz[step],aim/=(zyz[step]-(i==1));
			dfs(step+1,aim,now);
		}
		else break;
	}
}
ll ans[1005];int top;
int main(){
//	freopen("test.in","r",stdin);
	srand(19260817);
	ll n=read();int k=read();
	for(int i=1;i<=k;i++)q.push(1LL<<60);
	for(ll i=1;i*i<=n;i++)if(n%i==0){
		if(M_R::mr(i+1))zyz[++cnt]=i+1;
		if(i*i<n&&M_R::mr(n/i+1))zyz[++cnt]=(n/i+1);
	}
//	cout<<"finish1"<<endl;
	sort(zyz+1,zyz+1+cnt);
	//cout<<endl;
	//for(int i=1;i<=cnt;i++)cout<<zyz[i]<<" ";
	//cout<<endl<<endl;
	dfs(1,n,1);
//	cout<<"finish2"<<endl;
	while(!q.empty()){ans[++top]=q.top();q.pop();}
	for(int i=k;i>1;i--)printf("%lld ", ans[i]);
	printf("%lld\n", ans[1]);
	return 0;
}
/*3643->main改为:  
int main(){
	srand(19260817);
	ll n=read();
	q.push(1LL<<60);
	for(ll i=1;i*i<=n;i++)if(n%i==0){
		if(M_R::mr(i+1))zyz[++cnt]=i+1;
		if(i*i<n&&M_R::mr(n/i+1))zyz[++cnt]=(n/i+1);
	}
	sort(zyz+1,zyz+1+cnt);
	dfs(1,n,1);
	if(q.empty()||q.top()>(1LL<<31))return puts("-1"),0;
	printf("%lld\n", q.top());
	return 0;
}
*/
