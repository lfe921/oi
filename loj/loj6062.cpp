#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	inline char get(){
		static char C[10000000],*l=C,*r=C;
		return l==r&&(r=(l=C)+fread(C,1,10000000,stdin),l==r)?EOF:*l++;
	}
	template<typename Ty> inline void read(Ty &x) {
		x=0;int f=0;char ch=get();for(;ch<48||ch>57;ch=get())f|=ch=='-';
		for(;ch>47&&ch<58;ch=get())x=(x<<1LL)+(x<<3LL)+ch-'0';x=f?-x:x;
	}
	inline void print(int x){
		static int A[12];int Top=0;
		if(x==0){puts("0");return;}
		for(;x;x/=10)A[++Top]=x%10;
		for(;Top;putchar(A[Top--]+'0'));putchar(10);
	}
	int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
	int exgcd(int a,int b,int &x,int &y){
		if(b==0){x=1;y=0;return a;}int ret=exgcd(b,a%b,y,x);y-=a/b*x;return ret;
	}
	#define mod 998244353
	#define inf 0x3f3f3f3f
	ll Q_P(ll x,int y){
		ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;
	}
	ll Mul(ll x,ll y){return x*y%mod;}
	ll Div(ll x,ll y){return x*Q_P(y,mod-2)%mod;}
	template<typename Ty> inline int Add(Ty x,Ty y){x+=y;return x<mod?x:x-mod;}
	template<typename Ty> inline int Del(Ty x,Ty y){x-=y;return x<0?x+mod:x;}
	template<typename Ty> inline void Inc(Ty &x,Ty y){x+=y;x=x<mod?x:x-mod;}
	template<typename Ty> inline void Dec(Ty &x,Ty y){x-=y;x=x<0?x+mod:x;}
	#define pii pair<int,int> 
	#define MP make_pair
	#define fi first
	#define se second
	template<typename Ty> inline void updmax(Ty &x,Ty y){x=x>y?x:y;}
	template<typename Ty> inline void updmin(Ty &x,Ty y){x=x<y?x:y;}
	template<typename Ty> inline int Max(Ty x,Ty y){return x>y?x:y;}
	template<typename Ty> inline int Min(Ty x,Ty y){return x<y?x:y;}
	template<typename Ty> inline bool chkmax(Ty &x,Ty y){return x<y?x=y,1:0;}
	template<typename Ty> inline bool chkmin(Ty &x,Ty y){return x>y?x=y,1:0;}
}
using namespace Super;
int n,m,h,a[150005],b[150005];
int mn[600005],tag[600005],ans;
#define lid id<<1
#define rid lid|1
void build(int id,int l,int r){
	if(l==r){mn[id]=-l;return;}
	int mid=(l+r)>>1;build(lid,l,mid);
	build(rid,mid+1,r);mn[id]=Min(mn[lid],mn[rid]);
}
void pushdown(int id){
	mn[lid]+=tag[id],tag[lid]+=tag[id];
	mn[rid]+=tag[id],tag[rid]+=tag[id];
}
void modify(int id,int l,int r,int ml,int mr,int v){
	if(l==ml&&r==mr){mn[id]+=v,tag[id]+=v;return;}
	if(tag[id])pushdown(id),tag[id]=0;int mid=(l+r)>>1;
	if(mid>=mr)modify(lid,l,mid,ml,mr,v);else
	if(mid<ml)modify(rid,mid+1,r,ml,mr,v);else
	modify(lid,l,mid,ml,mid,v),modify(rid,mid+1,r,mid+1,mr,v);
	mn[id]=Min(mn[lid],mn[rid]);
}
void Modify(int ml,int mr,int v){
	if(ml<=mr)modify(1,1,m,ml,mr,v);
}
int main(){
	read(n),read(m),read(h);
	for(int i=1;i<=m;i++)read(b[i]);
	sort(b+1,b+1+m),build(1,1,m);
	for(int i=1;i<m;i++){
		read(a[i]),a[i]=lower_bound(b+1,b+1+m,h-a[i])-b;
		Modify(a[i],m,1);
	}
	for(int i=m;i<=n;i++){
		read(a[i]),a[i]=lower_bound(b+1,b+1+m,h-a[i])-b;
		Modify(a[i],m,1),ans+=(mn[1]>=0),Modify(a[i-m+1],m,-1);
	}
	printf("%d\n", ans);
	return 0;
}
