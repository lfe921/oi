#include<bits/stdc++.h>
#define po(i,j) ((i-1)*m+j)
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[1005][1005],stx,sty,f[1005][1005];
struct point{
	int x,y,v;
	inline bool operator < (const point &B) const {return v<B.v;}
}v[1000005];
#define X v[i].x
#define Y v[i].y
int sum,sumx,sumy,sumx_2,sumy_2;
inline int mul(int x,int y){x=1LL*x*y%mod;return x;}
inline int Q_P(int x,int y){int R=1;for(;y;y>>=1,x=mul(x,x))if(y&1)R=mul(R,x);return R;}
inline int Inv(int x){return x==0?-1:Q_P(x,mod-2);}
inline void add(int &x,int y){x+=y;x=x>=mod?x-mod:x<0?x+mod:x;}
inline int Add(int x,int y){x+=y;x=x>=mod?x-mod:x<0?x+mod:x;return x;}
int main(){
	n=read(),m=read();
	for(int i=1,p;i<=n;i++)for(int j=1;j<=m;j++)
		p=po(i,j),a[i][j]=read(),v[p]=(point){i,j,a[i][j]};
	stx=read(),sty=read();
	sort(v+1,v+1+n*m);
	for(int l=1,r,up=n*m;l<=up;l=r){
		for(r=l;r<=up&&v[r].v==v[l].v;r++);
		int inv=Inv(l-1);
		if(l!=1)for(int i=l;i<r;i++){
			add(f[X][Y],mul(sum,inv));
			add(f[X][Y],Add(mul(X,X),mul(Y,Y)));
			add(f[X][Y],mul(sumx_2,inv));
			add(f[X][Y],mul(sumy_2,inv));
			add(f[X][Y],mul(mul(-(X<<1),sumx),inv));
			add(f[X][Y],mul(mul(-(Y<<1),sumy),inv));
		}
		for(int i=l;i<r;i++){
			add(sum,f[X][Y]),add(sumx,X),add(sumy,Y);
			add(sumx_2,mul(X,X)),add(sumy_2,mul(Y,Y));
		}
	}
	printf("%d\n", f[stx][sty]);
	return 0;
}
