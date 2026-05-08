#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,k,a[100005],q[100005],top,now;
long long dp[100005][2],sum[100005];
double xielv(int j,int k){
	return (double)(sum[k]*sum[k]-sum[j]*sum[j]+
			dp[j][now^1]-dp[k][now^1])/(double)(sum[k]-sum[j]);
}
void DP(int x){
	int head=1,tail=0;now^=1;
	for(int i=x;i<=n;i++){
		while(head<tail&&xielv(q[tail-1],q[tail])>xielv(q[tail],i-1))tail--;
		q[++tail]=i-1;
		while(head<tail&&xielv(q[head],q[head+1])<sum[i])head++;
		int hd=q[head];
		dp[i][now]=dp[hd][now^1]+(sum[i]-sum[hd])*sum[hd];
	}
}
int main(){
	n=read(),k=read();
	for(int i=1;i<=n;i++){
		a[++top]=read();
		if(!a[top])top--;
		else sum[top]=sum[top-1]+a[top];
	}
	n=top;
//	for(int i=1;i<=n;i++)cout<<a[i]<<" "<<sum[i]<<endl;
	for(int i=1;i<=k;i++)DP(i);
	printf("%lld\n", dp[n][now]);
	return 0;
}
/*
7 3
4 1 3 4 0 2 3
*/
