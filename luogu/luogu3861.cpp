#include<bits/stdc++.h>
#define maxn 10005
#define mod 998244353
#define ll long long
#define chu (ys[i]/ys[j])
#define rep(aa,bb,cc) for(ll aa=bb;aa<=cc;aa++)
#define go1 n=read();if(rmb[n])printf("%lld\n", rmb[n]);
#define go2 else{get_ys();reset();dp();}
#define go go1 go2
#define just_do_it ll T=read();while(T--){go}
using namespace std;
inline ll read() {
	ll x=0,f=1;char ch=getchar();
	for(; !isdigit(ch); ch=getchar())if(ch=='-')f=-1;
	for(; isdigit(ch); ch=getchar())x=x*10+ch-'0';
	return x*f;
}
ll n,f[maxn][maxn],nn,tot,ys[maxn];//保存因数
ll mnpos[maxn*100],mxpos[maxn*100];//保存因数位置(n<=10^12，很坑)
map<ll,ll> rmb;
void get_ys() {
	nn=sqrt(n),tot=0;
	//memset(ys,0,sizeof(ys));
	if(!(n%nn)) {
		ys[++tot]=nn;
		if(nn*nn!=n)ys[++tot]=n/nn;
	}
	rep(i,1,nn-1)if(!(n%i))
		ys[++tot]=i,ys[++tot]=n/i;
	stable_sort(ys+1,ys+1+tot);
}
void reset() {
	rep(i,1,tot)rep(j,1,tot)f[i][j]=0;
	rep(i,1,tot)f[i][i]=1;
	rep(i,1,tot) {
		if(ys[i]<=nn)mnpos[ys[i]]=i;
		else mxpos[n/ys[i]]=i;
	}
}
void dp() {
	rep(i,1,tot) rep(j,1,tot) {
		f[i][j]+=f[i][j-1];
		if(i>j)if(!(ys[i]%ys[j])) {
				if(chu<=nn)f[i][j]+=f[mnpos[chu]][j-1];
				else f[i][j]+=f[mxpos[n/chu]][j-1];
			}
		f[i][j]%=mod;
	}
	printf("%lld\n", f[tot][tot]-1);
	rmb[n]=f[tot][tot]-1;
}
int main() {
	just_do_it
	return 0;
}
