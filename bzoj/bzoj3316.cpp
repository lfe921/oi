#include<bits/stdc++.h>
#define db double
#define eps 1e-7
#define ll long long
#define hd HD[P]
#define tl TL[P]
#define q Q[P]
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,L,R,a[200005];
ll sum[200005];
ll gcd(ll x,ll y){return y==0?x:gcd(y,x%y);}
struct fs{
	ll fz,fm;
	void print(){printf("%lld/%lld\n", fz, fm);}
	void in(ll x,ll y){
	//	cout<<x<<" "<<y<<endl;
	   ll _gcd=gcd(x,y);fz=x/_gcd,fm=y/_gcd;
	}
}ans;
double s[200005];
int HD[2],TL[2],Q[2][200005];
bool check(double mid){
//	cout<<mid<<endl;
	for(int i=1;i<=n;i++)
	   s[i]=s[i-1]+(db)a[i]-mid;
	HD[0]=HD[1]=1,TL[0]=TL[1]=0;
//	Q[1][1]=0,TL[1]=1;
	for(int i=L,P=0;i<=n;i++,P^=1){
	   while(hd<=tl&&s[i-L]<s[q[tl]])tl--;
	   q[++tl]=i-L;
	   while(hd<=tl&&q[hd]<i-R)hd++;
	   if(hd<=tl&&s[i]>=s[q[hd]]){
		  ans.in(sum[i]-sum[q[hd]],i-q[hd]);
		  return 1;
	   }
	}
	return 0;
}
int main(){
//	freopen("test.in","r",stdin);
	n=read(),L=read(),R=min(read(),n);
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)a[i+n]=a[i];
	double l=0,r=0,mid=0;int T=50;
	for(int i=1;i<=n;i++)
	   l=min(l,(db)a[i]),r=max(r,(db)a[i]);
	n<<=1;L&1?L++:0;R&1?R--:0;
	for(int i=1;i<=n;i++)sum[i]=sum[i-1]+a[i];
	for(mid=(l+r)/2.0;T--;mid=(l+r)/2.0){
	   if(check(mid))l=mid;else r=mid;
	}
//	printf("Ans:: \n%lf\n", mid);
	ans.print();
	return 0;
}
