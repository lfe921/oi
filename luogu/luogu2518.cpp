#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline ll read(){ll x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define maxn 200005
using namespace std;
fastread
ll shu[51],cishu[10],all,all2,ans;
char ch;
ll C(ll n,ll m){
	if(m==1)return n;
	else if(m==0||m==n)return 1;
	else if(m>n)return 0;
	return C(n-1,m)+C(n-1,m-1);
}
int c[1005][1005];
ll rmbC(ll n,ll m){
	if(c[n][m])return c[n][m];
	if(m==1)return n;
	else if(m==0||m==n)return 1;
	else if(m>n)return 0;
	return c[n][m]=rmbC(n-1,m)+rmbC(n-1,m-1);
}
ll get(){
	ll ret=1,num=all2;
	rep(i,0,9)if(cishu[i])
		ret*=rmbC(num,cishu[i]),num-=cishu[i];
	return ret;
}
int main(){
	while(~scanf("%c", &ch))
		if(isdigit(ch)){
			shu[++all]=ch-'0';
			cishu[shu[all]]++;
		}
	all2=all;
	while(--all2){
		rep(i,0,shu[all-all2]-1){
			if(cishu[i]){
				cishu[i]--;
				ans+=get();
				cishu[i]++;
			}
		}
		cishu[shu[all-all2]]--;
	}
	return printf("%lld\n", ans),0;
}
