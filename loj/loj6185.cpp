#include<bits/stdc++.h>
using namespace std;
#define ll long long
inline char get(){
	static char C[10],*l=C,*r=C;
	return l==r&&(r=(l=C)+fread(C,1,10,stdin),l==r)?EOF:*l++;
}
template<typename Ty> inline void read(Ty &x) {
	x=0;int f=0;char ch=get();for(;ch<48||ch>57;ch=get())f|=ch=='-';
	for(;ch>47&&ch<58;ch=get())x=(x<<1LL)+(x<<3LL)+ch-'0';x=f?-x:x;
}
#define mod 1000000007
int Mul(ll x,ll y){return x*y%mod;}
inline void Inc(int &x,int y){x+=y;x=x<mod?x:x-mod;}
const int inv2=500000004;
const int inv6=166666668;
int C2(int x){x=x+2-1;return (ll)x*(x-1)/2%mod;}
int C3(int x){x=x+3-1;return Mul(Mul(Mul(x,x-1),x-2),inv6);}
int n,f[405];
int main(){
	read(n),f[1]=1;
	for(int i=1;i<n;i++){
		f[i+1]=f[i];
		for(int j=1,u=(i+1)>>1;j<u;j++)
			Inc(f[i+1],Mul(f[j],f[i-j]));
		if(!(i&1))Inc(f[i+1],C2(f[i>>1]));
		for(int j=1,u=i/3;j<=u;j++)
			for(int p=j,q=i-j-p;p<=q;p++,q--)
				j==q?Inc(f[i+1],C3(f[j])):
				j==p?Inc(f[i+1],Mul(C2(f[j]),f[q])):
				p==q?Inc(f[i+1],Mul(f[j],C2(f[p]))):
				Inc(f[i+1],Mul(Mul(f[j],f[p]),f[q]));
	}
	printf("%d\n", f[n]);
	return 0;
}
