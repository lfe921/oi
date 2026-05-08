#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define fin(x) freopen(x".in","r",stdin)
#define fout(x) freopen(x".out","w",stdout)
using namespace std;
fastread
int prime[50005],mu[50005],sum[50005],a,b,c,d,k;
bool is_prime[50005];
void init() {
	int pnum=0;
	memset(is_prime,1,sizeof(is_prime));
	memset(sum,0,sizeof(sum));
	mu[1]=sum[1]=1;
	rep(i,2,50000){
		if(is_prime[i]){
			prime[++pnum] = i;
			mu[i]=-1;
		}
		for(int j=1;j<=pnum&&i*prime[j]<=50000;j++) {
			is_prime[i*prime[j]]=0;
			if(i%prime[j]==0) {
				mu[i*prime[j]]=0;
				break;
			}
			mu[i*prime[j]]=-mu[i];
		}
		sum[i]=sum[i-1]+mu[i];
	}
}
int calc(int l,int r){
	if(l>r)swap(l,r);
	int ans=0;
	for(int i=1,last=0;i<=l;i=last+1){
		last=min((l/(l/i)),(r/(r/i)));
		ans+=(l/i)*(r/i)*(sum[last]-sum[i-1]);
	}
	return ans;
}
int ans;
int main() {
	init();
	int rd(T);
	while(T--) {
		ans=0;
		rd(a),rd(b),rd(c),rd(d),rd(k);
		b/=k,d/=k,a=(a-1)/k,c=(c-1)/k;
		ans=ans+calc(b,d)-calc(a,d)-calc(c,b)+calc(a,c);
		printf("%d\n", ans);
	}
}
