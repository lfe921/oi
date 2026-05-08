#include<bits/stdc++.h>
#define ll long long
#define db long double
#define MP make_pair
#define fi first
#define se second
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
int n;ll Gcd,ans,vtot,sum[200005];vector<pair<ll,ll> > v[200005];
struct node{
	ll w,h,cnt;
	void Read(){w=read(),h=read(),cnt=read(),Gcd=gcd(Gcd,cnt);}
	inline bool operator < (const node &B) const {return w==B.w?h<B.h:w<B.w;}
}a[200005];
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i].Read();
	sort(a+1,a+1+n),a[0].w=-1;
	for(int i=1;i<=n;i++){
		if(a[i].w!=a[i-1].w)vtot++;
		v[vtot].push_back(MP(a[i].h,a[i].cnt)),sum[vtot]+=a[i].cnt;
	}
	for(int i=2;i<=vtot;i++){
		if(v[i].size()!=v[i-1].size())goto nosol;
		for(int j=0;j<(int)v[i].size();j++){
			if(v[i][j].fi!=v[i-1][j].fi)goto nosol;
			if(abs((db)v[i][j].se/(db)sum[i]-(db)v[i-1][j].se/(db)sum[i-1])>1e-7)goto nosol;
		}
	}
	for(int i=1,up=sqrt(Gcd);i<=up;i++)
		if(Gcd%i==0)ans+=(i*i==Gcd)?1:2;
	return printf("%lld\n", ans),0;
	nosol:;return puts("0"),0;
}
