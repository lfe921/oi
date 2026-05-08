#include<bits/stdc++.h>
#define ll long long
#define rd(a) a=read()
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline ll max(const ll &a,const ll &b) {return a>b?a:b;}
inline ll min(const ll &a,const ll &b) {return a<b?a:b;}
int n,C,D;
struct node{
	ll d,p,r,g,x,y;int id;
	inline void Read(){d=read(),p=read(),r=read(),g=read(),x=g,y=-p+r-g*d-g;}
	inline bool operator < (const node &B) const {return d<B.d;}
}a[100005],T[100005];
ll f[100005];
inline bool small(int i,int j){return a[i].x==a[j].x?a[i].y+f[a[i].id]<a[j].y+f[a[j].id]:a[i].x<a[j].x;}
struct point{
	ll x,y;
	point(ll X=0,ll Y=0):x(X),y(Y) {}
	inline point operator + (const point &P) const {return point(x+P.x,y+P.y);}
	inline point operator - (const point &P) const {return point(x-P.x,y-P.y);}
	inline double operator ^ (const point &P) const {return (double)x*P.y-(double)y*P.x;} 
}p[100005],tb[100005];
ll calc(ll k,point P){return k*P.x+P.y;}
void cdq(int l,int r){
	if(l==r){f[l]=max(f[l],f[l-1]);return;}
	int mid=(l+r)>>1;cdq(l,mid);int top=0;
	for(int i=l;i<=mid;i++)if(f[a[i].id]>=a[i].p)
		p[++top]=point(a[i].x,a[i].y+f[a[i].id]);
	int hd=1,tl=0;
	for(int i=1;i<=top;tb[++tl]=p[i],i++)
		for(;tl>1&&((tb[tl]-tb[tl-1])^(p[i]-tb[tl-1]))>=0;tl--);
	for(int i=mid+1;i<=r;i++){
		for(;hd<tl&&calc(a[i].d,tb[hd+1])>=calc(a[i].d,tb[hd]);hd++);
		if(hd<=tl)f[i]=max(f[i],calc(a[i].d,tb[hd]));
	}
	cdq(mid+1,r);int po1=l,po2=mid+1;
	for(int i=l;i<=r;i++)
		(po2>r||(po1<=mid&&small(po1,po2)))?T[i]=a[po1++]:T[i]=a[po2++];
	for(int i=l;i<=r;i++)a[i]=T[i];
}
int main(){
	for(int T=1;~scanf("%d%d%d", &n, &C, &D)&&(n|C|D);){
		for(int i=1;i<=n;i++)a[i].Read();
		a[++n].d=D+1,sort(a+1,a+1+n);
		for(int i=1;i<=n;i++)a[i].id=i,f[i]=0;
		f[0]=C,cdq(1,n);
		printf("Case %d: %lld\n", T++, f[n]);
	}
	return 0;
}
