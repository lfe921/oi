//f[i]表示考虑在i-n建站，且i有建的最大节省代价.
//则f[i]=max{f[j]+sum[i]*(j-i)}-a[i] (sum[i]是b[i]的前缀和).
#include<bits/stdc++.h>
#define ll long long
#define inf 9000000000000000000
#define MAX 1000000000000000000LL
using namespace std;
inline int read(){
    int x=0,f=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
    for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
    return x*f;
}
int n,head=1,tail=1,q[1000005];
ll a[1000005],b[1000005],all,ans,f[1000005],sum[1000005];
double cal(int j,int k) {
	return (double)(f[k]-f[j])/(double)(j-k);
}
int main() {
	n=read();
	for(int i=1; i<=n; i++)a[i]=read();
	for(int i=1; i<=n; i++)
		b[i]=read(),sum[i]=sum[i-1]+b[i],all+=b[i]*(n-i);
	all+=a[n],q[1]=n;
	for(int i=n-1; i; i--) {
		while(head<tail&&cal(q[head],q[head+1])>sum[i])head++;
		int hd=q[head];
		f[i]=f[hd]+sum[i]*(hd-i)-a[i];
		ans=max(ans,f[i]);
		while(head<tail&&cal(q[tail],i)>cal(q[tail-1],q[tail]))tail--;
		q[++tail]=i;
	}
	printf("%lld",all-ans);
	return 0;
}
