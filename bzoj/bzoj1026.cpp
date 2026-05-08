/*#include<bits/stdc++.h>
#define ll long long
using namespace std;
int dp[105][105],base[105];
void init() {
	base[1]=1;
	for(int i=2; i<=10; i++)
		base[i]=base[i-1]*10;
	for(int i=0; i<=9; i++)
		dp[1][i]=1;
	for(int i=2; i<=10; i++)
		for(int j=0; j<=9; j++)
			for(int k=0; k<=9; k++)
				if(abs(j-k)>=2)
					dp[i][j]+=dp[i-1][k];
}
int bits[105];
int calc_bits(int x) {
	int i=1;
	for(i=1; x; i++) {
		bits[i]=x%10;
		x/=10;
	}
	bits[i]=0;
	return i-1;
}
int calc(int n) {
	int ans=0;
	int len=calc_bits(n);
	for(int i=1; i<len; i++)
		for(int j=1; j<=9; j++)
			ans+=dp[i][j];
	for(int i=1; i<bits[len]; i++)
		ans+=dp[len][i];
	for(int i=len-1; i>=1; i--) {
		if(i==1) {
			for(int j=0; j<=bits[i]; j++)
				if(abs(bits[i+1]-j)>=2)
					ans+=dp[i][j];
		} else {
			for(int j=0; j<bits[i]; j++)
				if(abs(bits[i+1]-j)>=2)
					ans+=dp[i][j];
		}
		if(abs(bits[i]-bits[i+1])<2) break;
	}
	return ans;
}
int main() {
	init();
	int a,b;
	scanf("%d%d", &a, &b);
	printf("%d", calc(b)-calc(a-1));
	return 0;
}*/
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
ll A,B,dp[15][15];
int n,a[15];
void init(){
	A=read(),B=read();
	rep(i,0,9)dp[1][i]=1;
	rep(i,2,10)rep(j,0,9)rep(k,0,9)
		if(abs(j-k)>=2)dp[i][j]+=dp[i-1][k];
}
ll calc(ll x){
	n=0;
	ll ans=0;
	if(x==0)return x;
	memset(a,0,sizeof(a));
	while(x>0){
		a[++n]=x%10;
		x/=10;
	}
	rep(i,1,a[n]-1)ans+=dp[n][i];
	dep(i,n-1,1)rep(j,1,9)ans+=dp[i][j];
	dep(i,n-1,1){
		rep(j,0,a[i]-1)if(abs(a[i+1]-j)>=2)ans+=dp[i][j];
		if(abs(a[i+1]-a[i])<2)break;
	}
	return ans;
}
int main(){
	init();
	printf("%lld\n", calc(B+1)-calc(A));
	return 0;
}
