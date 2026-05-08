//不翻倍的话，≤a/2或≥a的随意选k个，翻倍的话，≥a且<2a的数必须翻倍
#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int fac[100005],inv[100005],n,k;
int Q_P(int x,int y){
	int ret=1;
	for(;y;y>>=1,x=(ll)x*x%mod)
		if(y&1)ret=(ll)ret*x%mod;
	return ret;
}
void init(){
	fac[0]=inv[0]=1;
	for(int i=1;i<=100000;i++)fac[i]=(ll)fac[i-1]*i%mod;
	inv[100000]=Q_P(fac[100000],mod-2);
	for(int i=100000;i>=2;i--)inv[i-1]=(ll)inv[i]*i%mod;
//	for(int i=1;i<=10;i++)cout<<fac[i]<<" ";cout<<endl;
//	for(int i=1;i<=10;i++)cout<<inv[i]<<" ";cout<<endl;
}
struct node{
	int v,id,rnk;
}a[100005];
bool cmp(node A,node B){
	return A.v==B.v?A.id<B.id:A.v<B.v;
}
int ans[100005];
int B_S_H(int l,int r,int x){
	for(int mid=(l+r)>>1;l<r;mid=(l+r)>>1)
		if(a[mid].v<x)l=mid+1;else r=mid;
	return l;
}
int B_S_D(int l,int r,int x){
	for(int mid=(l+r+1)>>1;l<r;mid=(l+r+1)>>1)
		if(a[mid].v<x)l=mid;else r=mid-1;
	return l;
}
int C(int n,int m){
	if(m>n||m<0)return 0;return (ll)fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int main(){
//	freopen("test.in","r",stdin);
	init(),n=read(),k=read();
	for(int i=1;i<=n;i++)
		a[i].v=read(),a[i].id=i;
	sort(a+1,a+1+n,cmp),a[1].rnk=1;
	for(int i=2;i<=n;i++){
		if(a[i].v==a[i-1].v)a[i].rnk=a[i-1].rnk;
		else a[i].rnk=i;
	}
	for(int i=1;i<=n;i++){
		int half=B_S_H(1,n,(a[i].v+1)>>1);
		int ans1=C(half+n-a[i].rnk-1,k);
		int doub=B_S_D(1,n,a[i].v<<1);
		int ans2=C(n-doub+a[i].rnk-1,k-(doub-a[i].rnk)-1);
		ans[a[i].id]=(ans1+ans2)%mod;
	}
	for(int i=1;i<=n;i++)printf("%d\n", ans[i]);
	return 0;
}
