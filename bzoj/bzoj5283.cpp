//https://blog.csdn.net/KsCla/article/details/79500222
#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int T,sqr,n,ans[500005],fac[500005],inv[500005],Inv[500005];//,Invfac[250005],facfac[250005];
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=(ll)ret*x%mod;
	return ret;
}
void init(){
	fac[0]=inv[0]=inv[1]=Inv[0]=1;//=Invfac[0]=facfac[0]=1;
	for(int i=2;i<=500000;i++)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
	for(int i=1;i<=500000;i++)
		fac[i]=(ll)fac[i-1]*i%mod,Inv[i]=(ll)Inv[i-1]*inv[i]%mod;
	//	Invfac[i]=(ll)Invfac[i-1]*Inv[i]%mod;
	//	facfac[i]=(ll)facfac[i-1]*fac[i]%mod;
}
int C(int x,int y){
	return (int)((ll)fac[x]*Inv[y]%mod*Inv[x-y]%mod);
}
int invC(int x,int y){
	return (int)((ll)Inv[x]*fac[y]%mod*fac[x-y]%mod);
}
struct query{
	int id,x,y,l,r;
	bool operator < (const query &B) const {return l==B.l?r<B.r:l<B.l;}
}q[250005];
//					min(n,m)-1
//(max(0,n-m)+C(n,n+m)+¡ÆC(i,n+m))/C(n,n+m)
//					  i=0

//			 m
//F(n,m)±íÊ¾ ¡ÆC(i,n)
//			i=1

//F(n,m+1)=F(n,m)+C(m+1,n)
//F(n+1,m)=F(n,m)*2-C(m,n)
int main() {
//	freopen("test.in","r",stdin);
	T=read(),sqr=sqrt(T),read();
	for(int i=1;i<=T;q[i].id=i,i++){
		q[i].x=read(),q[i].y=read();
		q[i].l=(q[i].x+q[i].y)/sqr,q[i].r=min(q[i].x,q[i].y)-1;
	}
	sort(q+1,q+1+T);init();
//	for(int i=1;i<=10;i++)
//		cout<<fac[i]<<" "<<inv[i]<<" "<<Inv[i]<<endl;
//	cout<<endl;
	for(int i=1,l=0,r=0,ret=1,L,R;i<=T;i++){
		L=q[i].x+q[i].y,R=min(q[i].x,q[i].y)-1;
		while(l<L)ret=((ll)(ret<<1)-C(l++,r)+mod)%mod;
		while(l>L)ret=(ll)(ret+C(--l,r))*inv[2]%mod;
		while(r<R)ret=(ret+C(l,++r))%mod;
		while(r>R)ret=(ret-C(l,r--)+mod)%mod;
		ans[q[i].id]=((ll)ret*invC(L,q[i].y)+max(q[i].x-q[i].y,0))%mod;
	}
	for(int i=1;i<=T;i++)printf("%d\n", ans[i]);
	return 0;
}
