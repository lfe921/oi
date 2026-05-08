#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline ll sum(ll x,ll y){x+=y;return x<mod?x:x-mod;}
inline ll del(ll x,ll y){x-=y;return x<0?x+mod:x;}
int n,Q,a[200005],w[200005];
struct bit{
	ll c[200005],R;
	void add(int x,ll v){for(;x<=n;x+=(x&-x))c[x]+=v;}
	ll ask(int x){for(R=0;x;x-=(x&-x))R+=c[x];return R;}
	ll ask(int l,int r){return ask(r)-ask(l);}
}t1,t2;
int main(){
	n=read(),Q=read();
	for(int i=1;i<=n;i++)a[i]=read()-i;
	for(int i=1;i<=n;i++)w[i]=read();
	for(int i=1;i<=n;i++)
		t1.add(i,w[i]),t2.add(i,1LL*a[i]*w[i]%mod);
	for(int x,y;Q--;){
		x=read(),y=read();
		if(x<0){
			x=-x,t1.add(x,-w[x]),t2.add(x,-1LL*a[x]*w[x]%mod);
			w[x]=y,t1.add(x,w[x]),t2.add(x,1LL*a[x]*w[x]%mod);
		}
		else {
			x--;ll tmp=t1.ask(x,y);int p,l=x,r=y;
			for(int M=(l+r)>>1;r-l>1;M=(l+r)>>1)
				((t1.ask(x,M)<<1LL)>tmp)?r=M:l=M;p=l+1;
			printf("%lld\n", sum(1LL*a[p]*del(t1.ask(x,p),t1.ask(p,y))%mod,del(t2.ask(p,y)%mod,t2.ask(x,p)%mod)));
		}
	}
	return 0;
}
