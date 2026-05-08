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
int prime[40005],p[40005],pcnt,mn[40005],bl[40005],inv[40005];//belong
bool no_prime[40005];
void init(){
	//线性求逆元 -> http://blog.miskcoo.com/2014/09/linear-find-all-invert
	inv[0]=inv[1]=1;
	for(int i=2;i<=40000;i++)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
	for(int i=2;i<=40000;i++){
	//	cout<<"xxs_"<<i<<endl;
		if(!no_prime[i]){
			prime[++pcnt]=i,mn[i]=i,bl[i]=pcnt;
			p[pcnt]=(ll)(i-1)*inv[i]%mod;
		}
	//	if(i==5227)cout<<"cut "<<no_prime[i]<<endl;
		for(int j=1;j<=pcnt&&i*prime[j]<=40000;j++){
			no_prime[i*prime[j]]=1,mn[i*prime[j]]=prime[j];
			if(i%prime[j]==0)break;
		}
	}
//	cout<<"xxs_finished"<<endl;
}
int phi(int x){
	int ret=x;
	for(int i=1;i<=pcnt&&prime[i]*prime[i]<=x;i++)if(x%prime[i]==0){
		ret=ret/prime[i]*(prime[i]-1);while(x%prime[i]==0)x/=prime[i];
	}
	if(x!=1)ret=ret/x*(x-1);
	return ret%mod;
}
int n,Q,a[50005],c[50005],op,x,y;
void mdf(int x,int v){for(;x<=n;x+=(x&-x))c[x]+=v;}
int ask(int x){int ret=0;for(;x;x-=(x&-x))ret+=c[x];return ret;}
#include<bitset>
struct seg_tree{
	int l,r,v;
	bitset<4215> bit;
}s[200005];
int q[50005],top;
void divid(int x){
	for(top=0;x>1;){
	//	cout<<x<<endl;
		int y=mn[x];q[++top]=y;
		while(x%y==0)x/=y;
	}
}
void build(int id,int l,int r){
//	cout<<"build "<<l<<" "<<r<<endl;
	s[id].l=l,s[id].r=r;
	if(l==r){
		a[l]=read();mdf(l,a[l]);
	//	cout<<l<<" "<<r<<endl;
		divid(a[l]);s[id].v=a[l];
		for(int i=1;i<=top;i++)s[id].bit[bl[q[i]]]=1;
		return;
	}
	int mid=(l+r)>>1,lid=id<<1,rid=lid|1;
	build(lid,l,mid),build(rid,mid+1,r);
	s[id].v=(ll)s[lid].v*s[rid].v%mod;
	s[id].bit=s[lid].bit|s[rid].bit;
}
void modify(int id,int po,int v){
	if(s[id].l==s[id].r){
		s[id].v=v;s[id].bit.reset();divid(v);
		for(int i=1;i<=top;i++)s[id].bit[bl[q[i]]]=1;
		return;
	}
	int mid=(s[id].l+s[id].r)>>1,lid=id<<1,rid=lid|1;
	if(mid>=po)modify(lid,po,v);else modify(rid,po,v);
	s[id].v=(ll)s[lid].v*s[rid].v%mod;
	s[id].bit=s[lid].bit|s[rid].bit;
}
int ans;bitset<4215> Ans;
void query(int id,int l,int r){
	if(s[id].l==l&&s[id].r==r){
		ans=(ll)ans*s[id].v%mod;
		Ans|=s[id].bit;return;
	}
	int mid=(s[id].l+s[id].r)>>1;
	if(mid>=r)query(id<<1,l,r);else
	if(mid<l)query(id<<1|1,l,r);else
	query(id<<1,l,mid),query(id<<1|1,mid+1,r);
}
int main(){
//	freopen("test.in","r",stdin);
//	cout<<"wxh"<<endl;
	for(init(),n=read(),Q=read(),build(1,1,n);Q--;){
	//	cout<<"finished"<<endl;
		op=read(),x=read(),y=read();
		if(op==0)modify(1,x,y),mdf(x,-a[x]),a[x]=y,mdf(x,y);
		else if(op==1)printf("%d\n", phi(ask(y)-ask(x-1)));
		else {
			ans=1,Ans.reset(),query(1,x,y);
			for(int i=Ans._Find_first();i<(signed)Ans.size();i=Ans._Find_next(i))
				ans=(ll)ans*p[i]%mod;
			printf("%d\n", ans);
		}
	}
	return 0;
}
