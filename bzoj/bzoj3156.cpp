#include<bits/stdc++.h>
using namespace std;
inline long long read(){
    long long x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,q[1000005];
long long x[1000005],sum[1000005],dp[1000005],ans=(1LL<<60);
double xielv(long long j,long long k){
	return (double)(dp[j]-dp[k]-sum[j]+sum[k]+j-k+j*j-k*k)/(double)(j-k);
}
void DP(){
	int head=1,tail=1;
	for(int i=2;i<=n;i++){
		while(head<tail&&xielv(q[head],q[head+1])<i)head++;
		int hd=q[head];
		dp[i]=dp[hd]+sum[i-1]-sum[hd]-(long long)(i-hd-1)*hd+x[i];
		ans=min(ans,dp[i]+sum[n]-sum[i]-(long long)(n-i)*i);
		while(head<tail&&xielv(q[tail-1],q[tail])>xielv(q[tail],i))tail--;
		q[++tail]=i;
	}
	printf("%lld\n", ans);
}
int main(){
	n=read();
	for(int i=n;i>=1;i--)x[i]=read();
	for(int i=1;i<=n;i++)sum[i]=sum[i-1]+i;
	dp[1]=x[1],q[1]=1;
	DP();return 0;
}
/*
10
2 3 1 5 4 5 6 3 1 2
*/
