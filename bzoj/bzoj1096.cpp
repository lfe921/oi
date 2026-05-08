#include<bits/stdc++.h>
using namespace std;
inline long long read(){
    long long x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,q[1000005];
long long x[1000005],p[1000005],c[1000005],d[1000005],e[1000005],dp[1000005];
double xielv(int k,int j){
	return (double)(dp[j]-dp[k]+e[j]-e[k])/(double)(d[j]-d[k]);
}
void DP(){
	int head=0,tail=0;
	for(int i=1;i<=n;i++){
		while(head<tail&&xielv(q[head],q[head+1])<x[i])head++;
		int hd=q[head];
		dp[i]=dp[hd]+e[hd]-e[i]+(d[i]-d[hd])*x[i]+c[i];
		while(head<tail&&xielv(q[tail-1],q[tail])>xielv(q[tail],i))tail--;
		q[++tail]=i;
	}
	printf("%lld\n", dp[n]);
}
int main(){
	n=read();
	for(int i=1;i<=n;i++){
		x[i]=read(),p[i]=read(),c[i]=read();
		d[i]=d[i-1]+p[i],e[i]=e[i-1]+p[i]*x[i];
	}
	DP();return 0;
}
/*
3
0 5 10
5 3 100
9 6 10
*/
