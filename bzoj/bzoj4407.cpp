//https://blog.csdn.net/clover_hxy/article/details/63372408
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace R{
    char ch,B[1<<23],*S=B,*T=B;
    #define getc() (S==T&&(T=(S=B)+fread(B,1,1<<20,stdin),S==T)?0:*S++)
    #define isd(c) (c>='0'&&c<='9')
    #define isc(c) ((c>='a'&&c<='z')||(c>='A'&&c<='Z'))
    int aa,bb;int F(){
        while(ch=getc(),!isd(ch)&&ch!='-');ch=='-'?aa=bb=0:(aa=ch-'0',bb=1);
        while(ch=getc(),isd(ch))aa=(((aa<<2)+aa)<<1)+ch-'0';return bb?aa:-aa;
    }
    inline void fl(char *x,int st=0){
        char c=getc();
        int p=st-1;
        while(!isc(c)&&!isd(c)&&c!='-')c=getc();
        while(isc(c)||isd(c)||c=='-')x[++p]=c,c=getc();
        x[++p]=0;
    }
    #define gi F()
    #define BUFSIZE 5000000
    namespace fob {char b[BUFSIZE]={},*f=b,*g=b+BUFSIZE-2;}
    #define pob (fwrite(fob::b,sizeof(char),fob::f-fob::b,stdout),fob::f=fob::b,0)
    #define pc(x) (*(fob::f++)=(x),(fob::f==fob::g)?pob:0)
    struct foce {~foce() {pob; fflush(stdout);}} _foce;
    namespace ib {char b[100];}
    inline void pint(int x,bool fg=1){
        if(x==0) {pc(48);pc('\n'); return;}
        if(x<0) {pc('-'); x=-x;} 
        char *s=ib::b;
        while(x) *(++s)=x%10, x/=10;
        while(s!=ib::b) pc((*(s--))+48);
        if(fg)pc('\n');else pc(' ');
    }
}
#define mod 1000000007
ll f[5000005],g[5000005],ans;
//f[T]:∑μ(T/d)*(d^k)
//	  d|T
ll Q_P(ll x,int y){
	ll ret=1;x%=mod;
	for(;y;y>>=1,(x*=x)%=mod)
		if(y&1)(ret*=x)%=mod;
	return ret;
}
int prime[5000005],pcnt,k,T,n,m;
bool not_prime[5000005];
#define N 5000000
#define p mod
void init(){
	f[1]=1;
	for(int i=2;i<=5000000;i++){
		if(!not_prime[i]){
			prime[++pcnt]=i;
			g[pcnt]=Q_P(i,k);
			f[i]=(g[pcnt]-1+mod)%mod;
		}
		for(int j=1;j<=pcnt&&i*prime[j]<=5000000;j++){
			not_prime[i*prime[j]]=1;
			if(i%prime[j]==0)
				{f[i*prime[j]]=f[i]*g[j]%mod;break;}
			else f[i*prime[j]]=f[i]*f[prime[j]]%mod;
			//当a,b互质的时候，我们可以利用积性函数的性质h(a*b)=h(a)*h(b). 
			//当a,b不互质的时候， h(pi^xi)=μ(1)*(pi^xi)^k+μ(pi)*(pi*(xi-1))^k，剩下的项μ都是0 . 
		}
	}
	for(int i=1;i<=5000000;i++)f[i]=(f[i-1]+f[i])%mod;//前缀和. 
}
int main(){
//	freopen("test.in","r",stdin);
	for(T=read(),k=read(),init();T--;ans=0){
		n=read(),m=read();if(n>m)n^=m^=n^=m;
		for(int i=1,j=0;i<=n;i=j+1){
			j=min(n,min(n/(n/i),m/(m/i)));
			ll tmp=(ll)(n/i)*(m/i)%mod;
			(ans+=(ll)tmp*(f[j]-f[i-1]+mod)%mod)%=mod;
		}
		printf("%lld\n", (ans%mod+mod)%mod);
	}
	return 0;
}
