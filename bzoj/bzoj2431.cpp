#include<bits/stdc++.h>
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
int n,k,f[1005],sum[1005];
int main(){
//	freopen("test.in","r",stdin);
	n=read(),k=read(),f[0]=1;
	for(int i=0;i<=k;i++)sum[i]=1;
	for(int i=2;i<=n;i++){
		for(int j=1;j<=k;j++){
			if(j>=i)f[j]=((sum[j]-sum[j-i])%10000+10000)%10000;
			else f[j]=sum[j]%10000;
		}
		for(int j=1;j<=k;j++)
			sum[j]=(sum[j-1]+f[j])%10000;
	}
	R::pint(f[k]);
	return 0;
}
