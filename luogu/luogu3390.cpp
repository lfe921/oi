#include<bits/stdc++.h>
#define foor(aa,bb,cc) for(ll aa=bb;aa<=cc;aa++)
#define mod 1000000007
#define ll long long
using namespace std;
struct juzhen{
	ll a[105][105];
}ans,read;
ll n,k;
void multi(juzhen &x,juzhen y){
	juzhen tmp;
	foor(i,1,n)foor(j,1,n)tmp.a[i][j]=0;
	foor(i,1,n)foor(j,1,n)foor(k,1,n)
		(tmp.a[i][j]+=x.a[i][k]*y.a[k][j]%mod)%=mod;
	foor(i,1,n)foor(j,1,n)
		x.a[i][j]=tmp.a[i][j];
}
void mi(ll y){
	foor(i,1,n)foor(j,1,n)ans.a[i][j]=0;
	foor(i,1,n)ans.a[i][i]=1;
	while(y){
		if(y&1){
			multi(ans,read);
		}
		y>>=1;
		multi(read,read);
	}
}
int main(){
	scanf("%lld%lld", &n, &k);
	foor(i,1,n)foor(j,1,n)
		scanf("%d", &read.a[i][j]);
	mi(k);
	for(ll i=1;i<=n;i++){
		for(ll j=1;j<=n;j++){
			printf("%lld ", ans.a[i][j]);
		}
		printf("\n");
	}
	return 0;
}
