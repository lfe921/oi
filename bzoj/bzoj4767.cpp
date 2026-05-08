#include<bits/stdc++.h>
#define ll long long
#define wxh 1000000007
#define _ 1005
#define __ 1000005
using namespace std;
int n,Ex,Ey,Ax,Ay,Bx,By;
ll f[_],jie[__],invjc[__];
/*
有障碍点的网格图路径计数. 
先把所有关键点（障碍或者目标）排序, 
设f[i]为从原点出发到达第i个关键点且不经过其他任何一个关键点的路径条数, 
g[i][j]表示从i到j的所有路径条数，那么f[i]=g[0][i]-∑g[j][i]*f[j]
												j=1~i-1
*/
struct node{ int x,y; }a[_];
inline bool cmp(node q,node qq){ if(q.x==qq.x) return q.y<qq.y; return q.x<qq.x; }
inline ll fast_pow(ll x,ll y){ ll r=1; while(y>0) { if(y&1) r*=x,r%=wxh; x*=x; x%=wxh; y>>=1; } return r; }
inline ll C(ll x,ll y){ if(x<y) return 0; return jie[x]*invjc[y]%wxh*invjc[x-y]%wxh; }
inline int getint(){
	int w=0,q=0; char c=getchar(); while((c<'0'||c>'9') && c!='-') c=getchar();
	if(c=='-') q=1,c=getchar(); while (c>='0'&&c<='9') w=w*10+c-'0',c=getchar(); return q?-w:w;
}
inline void calc(int &x,int &y){
	ll a1,a2,b1,b2;
	a1=x*By-y*Bx; a2=Ax*By-Ay*Bx;
	b1=x*Ay-Ax*y; b2=Bx*Ay-Ax*By;
	if(a2==0 || b2==0) { x=-1; y=-1; return ; }
	if((a1/a2)*a2!=a1 || (b1/b2)*b2!=b1) { x=-1; y=-1; return ; }
	ll A=a1/a2,B=b1/b2;
	x=A; y=B;
}
int main(){
	Ex=getint(); Ey=getint(); n=getint();
	Ax=getint(); Ay=getint(); Bx=getint(); By=getint();
	calc(Ex,Ey);
	for(int i=1;i<=n;i++) {
		a[i].x=getint(),a[i].y=getint();
		calc(a[i].x,a[i].y);
		if(a[i].x<0 || a[i].y<0 || a[i].x>Ex || a[i].y>Ey)
			n--,i--;
	}
	a[0].x=a[0].y=0;
	a[++n].x=Ex; a[n].y=Ey;
	sort(a+1,a+n+1,cmp);
	int M=1000000;
	jie[0]=1;
	for(int i=1;i<=M;i++) jie[i]=jie[i-1]*i%wxh;
	invjc[0]=1; invjc[M]=fast_pow(jie[M],wxh-2);
	for(int i=M-1;i>=1;i--) invjc[i]=invjc[i+1]*(i+1)%wxh;
	for(int i=1;i<=n;i++) {
		f[i]=C(a[i].x+a[i].y,a[i].x);
		if(f[i]==0) continue;
		for(int j=1;j<i;j++) {
			f[i]-=(f[j]*C(a[i].x-a[j].x+a[i].y-a[j].y,a[i].x-a[j].x))%wxh;
			f[i]=(f[i]%wxh+wxh)%wxh;
		}
	}
	printf("%lld\n",f[n]);
	return 0;
}
