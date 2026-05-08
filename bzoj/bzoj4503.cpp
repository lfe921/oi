#include<bits/stdc++.h>
#define db long double
#define comp Complex
using namespace std;
namespace fushu{//复数 -> https://blog.csdn.net/archyli/article/details/55271674 
	struct Complex{
		db a,b;//实部,虚部. 
		comp(db A=0,db B=0) {a=A,b=B;}
		comp operator + (const comp &B) const {return comp(a+B.a,b+B.b);}
		comp operator - (const comp &B) const {return comp(a-B.a,b-B.b);}
		comp operator * (const comp &B) const {return comp(a*B.a-b*B.b,a*B.b+b*B.a);}
		comp operator / (const comp &B) const {
			db tmp=B.a*B.a+B.b*B.b;
			return comp(tmp*(a*B.a+b*B.b),tmp*(b*B.a-a*B.b));
		}
		comp operator / (const db &B) const {return comp(a/B,b/B);}
	};
	#define MP make_pair
	pair<comp,comp> sqr(comp t){
		db tmp=sqrt(t.a*t.a+t.b*t.b),x=sqrt((tmp+t.a)/2),y=sqrt((tmp-t.a)/2);
		return (t.b<0)?MP(comp(-x,y),comp(x,-y)):MP(comp(x,y),comp(-x,-y));
	}
}
using namespace fushu;
namespace FFT{
	int n=1,rev[1000000];
	const db pi=acos(-1);
	void dft(comp *a,int flag){
		for(int i=0;i<n;i++)
			if(i<rev[i])swap(a[i],a[rev[i]]);
		for(int len=2,mid;len<=n;len<<=1){
			mid=len>>1;
			comp spin=comp(cos(2*pi/len),flag*sin(2*pi/len));
			for(int j=0;j<n;j+=len){
				comp now=comp(1,0),tmp;
				for(int k=j;k<j+mid;k++){
					tmp=now*a[k+mid];
					a[k+mid]=a[k]-tmp;
					a[k]=a[k]+tmp;
					now=now*spin;
				}
			}
		}
		if(flag==-1)for(int i=0;i<n;i++)a[i].a/=n;
	}
}
using namespace FFT;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
char ss[1000000];
int n1,n2,s[1000000],t[1000000];
void init(){n=1;
	scanf("%s", ss),n1=strlen(ss);
	for(int i=0;i<n1;i++)s[i]=ss[i]-'a'+1;
	scanf("%s", ss),n2=strlen(ss);
	for(int i=0;i<n2;i++)t[i]=(ss[n2-i-1]=='?')?0:ss[n2-i-1]-'a'+1;
	int k=0;for(int mx=n1+n2-1;n<mx;n<<=1)k++;
	for(int i=0;i<n;i++)rev[i]=(rev[i>>1]>>1)|((i&1)<<(k-1));
}
//	 |T|-1
//A[i]=∑(S[i+j]-T[j])^2*T[j]
//	  j=0
comp a1[1000000],a2[1000000],b1[1000000],b2[1000000],ans[1000000];
db b3;
int cnt,Ans[1000000];
int main(){
//	freopen("test.in","r",stdin);
	init();
	for(int i=0;i<n1;i++)a1[i]=comp(2*s[i],0),a2[i]=comp(s[i]*s[i],0);
	for(int i=0;i<n2;i++)b1[i]=comp(t[i],0),b2[i]=comp(t[i]*t[i],0),b3+=t[i]*t[i]*t[i];
	dft(a1,1),dft(a2,1),dft(b1,1),dft(b2,1);
	for(int i=0;i<n;i++)ans[i]=a2[i]*b1[i]-a1[i]*b2[i];
	dft(ans,-1);
	for(int i=0;i<=n1-n2;i++)
		if(((int)(ans[n2+i-1].a+b3+0.5))==0)Ans[++cnt]=i;
	printf("%d\n", cnt);
	for(int i=1;i<=cnt;i++)printf("%d\n", Ans[i]);
	return 0;
}
