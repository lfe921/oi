//https://www.cnblogs.com/candy99/p/6611664.html
//https://www.cnblogs.com/xkui/p/4598596.html
//https://blog.csdn.net/tc_to_top/article/details/48319457
//https://blog.csdn.net/lych_cys/article/details/50268339
#include<bits/stdc++.h>
#define ll long long
#define MP make_pair
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace R{
    char ch,B[1<<23],*S=B,*T=B;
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
int prime[1000005],pcnt,g[10000005];
bool no_prime[10000005];
pair<int,int> last_prime[10000005];//表示最小质因数的次数次方，最小质因数的次数. 
void init(){
	g[1]=0;
	for(int i=2;i<=10000000;i++){
		if(!no_prime[i]){
			prime[++pcnt]=i,g[i]=1;
			last_prime[i]=MP(i,1);
		}
		for(int j=1;j<=pcnt&&i*prime[j]<=10000000;j++){
			int now=i*prime[j];no_prime[now]=1;
			if(i%prime[j]==0){
				last_prime[now]=MP(last_prime[i].first*prime[j],last_prime[i].second+1);
				int rest=i/last_prime[i].first;
				if(rest==1)g[now]=1;
				else g[now]=(last_prime[now].second==last_prime[rest].second)?-g[rest]:0;
				break;
			}
			last_prime[now]=MP(prime[j],1);
			g[now]=(last_prime[now].second==last_prime[i].second)?-g[i]:0;
		}
	}
	for(int i=1;i<=10000000;i++)g[i]+=g[i-1];
}
ll calc(int n,int m){
	if(n>m)n^=m^=n^=m;ll ret=0;
	for(int i=1,j;i<=n;i=j+1){
		j=min(n/(n/i),m/(m/i));
		ret+=(ll)(g[j]-g[i-1])*(n/i)*(m/i);
	}
	return ret;
}
int main(){
//	freopen("test.in","r",stdin);
	init();
	for(int T=read(),n,m;T--;){
		n=read(),m=read();
		printf("%lld\n", calc(n,m));
	}
	return 0;
}
