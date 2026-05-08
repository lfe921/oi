//http://www.cnblogs.com/GXZlegend/p/6957437.html
#include<bits/stdc++.h>
#define ll long long
#include<map>
#define pll pair<ll,ll>
#define MP make_pair
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace R{
    char ch,B[1<<23],*S=B,*T=B;
    #define BUFSIZE 5000000
    namespace fob {char b[BUFSIZE]={},*f=b,*g=b+BUFSIZE-2;}
    #define pob (fwrite(fob::b,sizeof(char),fob::f-fob::b,stdout),fob::f=fob::b,0)
    #define pc(x) (*(fob::f++)=(x),(fob::f==fob::g)?pob:0)
    struct foce {~foce() {pob; fflush(stdout);}} _foce;
    namespace ib {char b[100];}
    inline void pint(ll x,bool fg=1){
        if(x==0) {pc(48);pc('\n'); return;}
        if(x<0) {pc('-'); x=-x;} 
        char *s=ib::b;
        while(x) *(++s)=x%10, x/=10;
        while(s!=ib::b) pc((*(s--))+48);
        if(fg)pc('\n');else pc(' ');
    }
}
int prime[300005],pcnt;
bool no_prime[3000005];
ll mu[3000005],summu[3000005];
ll phi[3000005],sumphi[3000005];
void init(){
	mu[1]=phi[1]=summu[1]=sumphi[1]=1;
	for(int i=2;i<=3000000;i++){
		if(!no_prime[i])
			prime[++pcnt]=i,phi[i]=i-1,mu[i]=-1;
		for(int j=1;j<=pcnt&&i*prime[j]<=3000000;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){
				phi[i*prime[j]]=phi[i]*prime[j],mu[i*prime[j]]=0;
				break;
			}
			else phi[i*prime[j]]=phi[i]*(prime[j]-1),mu[i*prime[j]]=-mu[i];
		}
		summu[i]=summu[i-1]+mu[i];
		sumphi[i]=sumphi[i-1]+phi[i];
	}
}
map<ll,pll > mp;
map<ll,pll >::iterator it;
void query(ll n,ll &ans1,ll &ans2){
	if(n<=3000000){ans1=sumphi[n],ans2=summu[n];return;}
	it=mp.find(n);if(it!=mp.end())//¼ÇÒä»¯ËÑË÷.  
		{ans1=it->second.first,ans2=it->second.second;return;}
	ans1=n*(n+1)/2,ans2=1;
	for(ll i=2,j,Ans1,Ans2;i<=n;i=j+1){
		j=n/(n/i);
		query(n/i,Ans1,Ans2);
		ans1-=(j-(i-1))*Ans1;
		ans2-=(j-(i-1))*Ans2;
	}
	mp[n]=MP(ans1,ans2);
}
int main(){
//	freopen("test.in","r",stdin);
	init();
	for(int T=read();T--;){
		ll n=read(),ans1=0,ans2=0;
		query(n,ans1,ans2);
		printf("%lld %lld\n", ans1, ans2);
	}
	return 0;
}
