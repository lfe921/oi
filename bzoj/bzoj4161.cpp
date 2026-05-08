#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace _{
//				   k
//	对于递推式f(n)=Σa[i]*f[n-i]: 
//				  i=1 
//	正常矩阵快速幂是k^3*log(n)的. 
//	但是可以做到k^2*log(n)甚至klog(k)log(n)->FFT优化下面的东西. 
//	problem: 递推式如上，给出a1...ak以及f[0]...f[k-1]，求f[n]. 
	int n,k,A[2005],f[4005];
	inline void add(int &x,int y){x+=y;x=x<mod?x:x-mod;}
	struct node{
		int a[4005];
		inline node operator * (const node &B) const {
			node ret;for(int i=0;i<(k<<1);i++)ret.a[i]=0;
			for(int i=0;i<k;i++)for(int j=0;j<k;j++)
				add(ret.a[i+j],1LL*a[i]*B.a[j]%mod);
			for(int i=(k-1)<<1;i>=k;ret.a[i]=0,i--)
				for(int j=1;j<=k;j++)
					add(ret.a[i-j],1LL*ret.a[i]*A[j]%mod);
			return ret;
		}
	}a,b;
	void solve(){
		n=read(),k=read();
		for(int i=1;i<=k;i++)
			A[i]=read(),A[i]=A[i]<0?A[i]+mod:A[i];
		for(int i=0;i<k;i++)
			f[i]=read(),f[i]=f[i]<0?f[i]+mod:f[i];
		if(n<k){printf("%d\n", f[n]);return;}
		a.a[0]=1,b.a[1]=1,n-=k-1;
		for(;n;n>>=1,b=b*b)if(n&1)a=a*b;
		for(int i=k;i<=(k-1)<<1;i++)
			for(int j=1;j<=k;j++)add(f[i],1LL*f[i-j]*A[j]%mod);
		int ans=0;for(int i=0;i<k;i++)
			add(ans,1LL*f[k-1+i]*a.a[i]%mod);
		printf("%d\n", ans);
	}
}
int main(){
	_::solve();
	return 0;
}
