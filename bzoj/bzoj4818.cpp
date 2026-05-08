#include<bits/stdc++.h>
#define mod 20170408
using namespace std;
template<typename T> inline void read(T &x){
	x=0;bool f=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())f|=ch=='-';
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1LL)+(x<<3LL)+ch-'0';
	x=f?-x:x;
}
int n,m,p;
int pri[1280000],pcnt;
bool nop[20000005];
void init(){
	for(int i=2;i<=m;i++){
		if(!nop[i])pri[++pcnt]=i;
		for(int j=1;j<=pcnt&&i*pri[j]<=m;j++){
			nop[i*pri[j]]=1;if(i%pri[j]==0)break;
		}
	}
}
inline void Inc(int &x,int y){x+=y;x=x<mod?x:x-mod;}
inline int Del(int x,int y){x-=y;return x<0?x+mod:x;}
inline int Mul(long long x,long long y){return x*y%mod;}
inline int po(int x){return x<p?x:x-p;}
struct poly{
	int a[100];
	poly() {memset(a,0,sizeof(a));}
	inline poly operator * (const poly &B) const {
		poly ret;
		for(int i=0;i<p;i++)for(int j=0;j<p;j++)
				Inc(ret.a[po(i+j)],Mul(a[i],B.a[j]));
		return ret;
	}
}all,nopri;
poly Q_P(poly x,int y){
	poly ret;for(ret.a[0]=1;y;y>>=1,x=x*x)if(y&1)ret=ret*x;return ret;
}
int main(){
	read(n),read(m),read(p),init(),nop[1]=1;
	for(int i=1,P;i<=m;i++)
		P=i%p,all.a[P]++,nop[i]?nopri.a[P]++:0;
	all=Q_P(all,n),nopri=Q_P(nopri,n);
	printf("%d\n", Del(all.a[0],nopri.a[0]));
	return 0;
}
