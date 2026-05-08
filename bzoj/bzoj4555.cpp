#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace NTT{
	#define maxn 400005 
	const ll p1=998244353LL,g=3;//change
	int n,m,rev[maxn];//两个多项式的长度，反转数组. 
	ll a1[maxn],a2[maxn],ans[maxn];
	void Mul(int &x,int y,int M){x=1LL*x*y%M;}
	void MUL(ll &x,ll y,ll M){x=x*y%M;}
	int Q_P(int x,int y,int M){int R=1;for(;y;y>>=1,Mul(x,x,M))if(y&1)Mul(R,x,M);return R;}
	void DNT(ll *a,int n,bool f,int M){
		for(int i=0;i<n;i++)
			if(i<rev[i])swap(a[i],a[rev[i]]);
		for(int i=2,now=1;i<=n;now=i,i<<=1){
			int wn=Q_P(g,(M-1)/i,M);
			for(int j=0,w=1,x,y;j<n;j+=i,w=1){
				for(int k=j;k<j+now;k++,Mul(w,wn,M)){
					x=a[k],y=1LL*w*a[now+k]%M;
					a[k]=(x+y)%M,a[now+k]=(x-y+M)%M;
				}
			}
		}
		if(f)return;int inv=Q_P(n,M-2,M);
		for(int i=0;i<=n;i++)MUL(a[i],inv,M);
		for(int i=1;i<=(n>>1);i++)swap(a[i],a[n-i]);
	}
	void NTT(ll *a,ll *b,int len,int M){
		DNT(a,len,1,M),DNT(b,len,1,M);
		for(int i=0;i<len;i++)MUL(a[i],b[i],M);
		DNT(a,len,0,M);
	}
	int k;
	void Init(){
//		n=read(),m=read(),p=read();
//		for(int i=0;i<=n;i++)a1[i]=read();
//		for(int i=0;i<=m;i++)a2[i]=read();
		int Log=0;k=1;while(k<=n+m)k<<=1,Log++;
		for(int i=0;i<k;i++)rev[i]=(rev[i>>1]>>1)|((i&1)<<(Log-1));
	}
	void GetAns(){
		for(int i=0;i<=k;i++)ans[i]=a1[i];
	}
	void A_Mul_B(){
		NTT(a1,a2,k,p1),GetAns();
	}
}
using NTT::a1;using NTT::a2;using NTT::ans;
int n,fac[100005],inv[100005],_2[100005],Ans;
#define mod 998244353
inline int G(int x){return x==0?mod-1:x-1;}
int main(){
	n=read(),fac[0]=_2[0]=1;
	for(int i=1;i<=n;i++)fac[i]=1LL*fac[i-1]*i%mod;
	inv[n]=NTT::Q_P(fac[n],mod-2,mod);
	for(int i=n;i>=1;i--)inv[i-1]=1LL*inv[i]*i%mod;
	for(int i=1;i<=n;i++)
		_2[i]=_2[i-1]<<1,_2[i]=_2[i]>=mod?_2[i]-mod:_2[i];
	for(int i=1;i<=n;i++){
		a1[i]=i&1?mod-inv[i]:inv[i];
		a2[i]=1LL*inv[i]*NTT::Q_P(i-1,mod-2,mod)%mod*G(NTT::Q_P(i,n+1,mod))%mod;
	}
	a1[0]=a2[0]=1,a2[1]=n+1,NTT::n=NTT::m=n;
	NTT::Init(),NTT::A_Mul_B(),NTT::GetAns();
	for(int i=0;i<=n;i++){
		Ans+=1LL*fac[i]*_2[i]%mod*ans[i]%mod;
		Ans=Ans>=mod?Ans-mod:Ans;
	}
	printf("%d\n", Ans);
	return 0;
}
