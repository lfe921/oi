//https://www.cnblogs.com/GXZlegend/p/8619335.html
//打表程序.  
#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,f[2][134217735],cnt[134217735];
ll ans,fac=1;
ll pow(ll x , int y)
{
    ll ans = 1;
    while(y)
    {
        if(y & 1) ans = ans * x % mod;
        x = x * x % mod , y >>= 1;
    }
    return ans;
}
int main(){
	n=read()-1,f[0][0]=1;int pos;//n--:mx[1]一定=mx[0]+1 
	for(int i=1,d=1;i<=n;i++,d^=1){
		memset(f[d],0,sizeof(f[d]));
		for(int j=0;j<(1<<(i-1));j++){
			(f[d][j<<1]+=f[d^1][j])%=mod,pos=-1;
			for(int k=i-1;k>=0;k--){
				int t=((j>>k)<<(k+1))|(1<<k)|(j&((1<<k)-1));//强制将第k位变成1. 
				if(j&(1<<k))pos=k;if(k!=-1)t^=(1<<(pos+1));
				(f[d][t]+=f[d^1][j])%=mod;
			}
		}
	}
    for(int i = 1 ; i < (1 << n) ; i ++ ) cnt[i] = cnt[i - (i & -i)] + 1;
    for(int i = 0 ; i < (1 << n) ; i ++ ) ans = (ans + 1ll * f[n & 1][i] * (cnt[i] + 1)) % mod;
    for(int i = 1 ; i <= n + 1 ; i ++ ) fac = fac * i % mod;
    printf("%lld\n" , ans * pow(fac , mod - 2) % mod);
	return 0;
}
/*表.  
#include<bits/stdc++.h>
using namespace std;
int a[30]={0,1,499122178,2,915057326,540715694,946945688,422867403,
451091574,317868537,200489273, 976705134,705376344,662845575,331522185,
228644314,262819964,686801362,495111839,947040129,414835038,696340671,
749077581,301075008,314644758,102117126,819818153,273498600,267588741};
int main(){int n;cin>>n;cout<<a[n]<<endl;return 0;}
*/
