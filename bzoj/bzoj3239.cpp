//https://blog.csdn.net/Coldef/article/details/54917389
//https://blog.csdn.net/ww140142/article/details/47814095
#include<bits/stdc++.h>
#define ll long long
#define N 140142
using namespace std;
struct Hash_Set {
	ll head[N],X[N],val[N],next[N],tot;
	void clear() {
		tot=0;
		memset(head,0,sizeof(head));
		memset(next,0,sizeof(next));
		memset(val,-1,sizeof(val));
		memset(X,0,sizeof(X));
	}
	ll& operator [] (ll x) {
		ll index=x%N;
		for (ll i=head[index];i;i=next[i])
			if(X[i]==x)return val[i];
		next[++tot]=head[index];
		head[index]=tot;
		X[tot]=x;
		return val[tot];
	}
}Hash;
ll inv(ll x, ll mod) {
	ll ret=1,y=mod-2;
	for(;y;y>>=1,x=(x*x)%mod)
		if(y&1)ret=(ret*x)%mod;
	return ret;
}
ll BSGS(ll A,ll B,ll C) {
	Hash.clear();
	ll bk=ceil(sqrt(C)),i,j,k,D,temp;
	for(i=0,D=1;i<bk;i++,D=(D*A)%C)
		if(Hash[D]==-1)Hash[D]=i;
	temp=inv(D,C);
	for(i=0,k=B;i<=bk;i++,k=(k*temp)%C)
		if((j=Hash[k])!=-1)return i*bk+j;
	return -1;
}
int main() {
	ll A,B,C,ans;
	while(scanf("%lld%lld%lld", &C, &A, &B)!=EOF) {
		ans=BSGS(A,B,C);
		if(ans==-1)puts("no solution");
		else printf("%lld\n", ans);
	}
	return 0;
}
