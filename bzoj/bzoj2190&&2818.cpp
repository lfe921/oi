//2818
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,prime[1000005],pcnt,phi[10000005];
ll ans,sumphi[10000005];
bool no_prime[10000005];
void init(){
	for(int i=2;i<=n;i++){
		if(!no_prime[i]){
			prime[++pcnt]=i;
			phi[i]=i-1;
		}
		for(int j=1;j<=pcnt&&i*prime[j]<=n;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){
				phi[i*prime[j]]=phi[i]*prime[j];
				break;
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
	for(int i=2;i<=n;i++)sumphi[i]=sumphi[i-1]+phi[i];
}
int main(){
//	freopen("test.in","r",stdin);
	n=read();init();
	for(int i=1;i<=pcnt;i++)
		ans+=(sumphi[n/prime[i]]<<1LL)+1;
	printf("%lld\n", ans);
	return 0;
}
/*2190
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,prime[40005],pcnt,phi[40005],ans;
bool no_prime[40005];
void init(){
	phi[1]=1;
	for(int i=2;i<=n;i++){
		if(!no_prime[i])prime[++pcnt]=i,phi[i]=i-1;
		for(int j=1;j<=pcnt&&i*prime[j]<=n;j++){
			no_prime[i*prime[j]]=1;
			if(i%prime[j]==0){
				phi[i*prime[j]]=phi[i]*prime[j];
				break;
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
}
int main(){
//	freopen("test.in","r",stdin);
	n=read()-1;init();
	for(int i=1;i<=n;i++)
		ans+=phi[i];
	printf("%d\n", (ans<<1)+1);
	return 0;
}
*/
