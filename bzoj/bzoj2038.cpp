#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define fin(x) freopen(x".in","r",stdin)
#define fout(x) freopen(x".out","w",stdout)
using namespace std;
fastread
int n,m,c[50005],pos[50005],num;
ll ans;
ll gcd(ll a,ll b){
	if(b==0)return a;
	return gcd(b,a%b);
}
struct node{
	int l,r,id;
	ll a,b;
}a[50005];
bool cmp1(node A,node B){
	return pos[A.l]==pos[B.l]?A.r<B.r:A.l<B.l; 
}
int cnt[50005];
void modify(int x,bool add){
	ans-=cnt[x]*cnt[x];
	add?cnt[x]++:cnt[x]--;
	ans+=cnt[x]*cnt[x];
}
bool cmp2(node A,node B){return A.id<B.id;}
int main(){
	rd(n),rd(m),num=sqrt(n);
	rep(i,1,n)rd(c[i]);
	rep(i,1,m)rd(a[i].l),rd(a[i].r),a[i].id=i;
	rep(i,1,n)pos[i]=(i-1)/num+1;
	sort(a+1,a+1+m,cmp1);
	int l=1,r=0;
	rep(i,1,m){
		while(l<a[i].l)modify(c[l++],0);
		while(l>a[i].l)modify(c[--l],1);
		while(r<a[i].r)modify(c[++r],1);
		while(r>a[i].r)modify(c[r--],0);
		if(a[i].l==a[i].r){
			a[i].a=0,a[i].b=1;continue;
		}
		a[i].a=ans-(r-l+1);
		a[i].b=(ll)(r-l+1)*(r-l);
		//  sigma(cnt[i]^2-cnt[i])/((r-l+1)*(r-l))
		//    i在l到r之间出现过 
		ll tmp=gcd(a[i].a,a[i].b);
		a[i].a/=tmp,a[i].b/=tmp;
	}
	sort(a+1,a+1+m,cmp2);
	rep(i,1,m)printf("%lld/%lld\n", a[i].a, a[i].b);
	return 0;
}
/*
6 4
1 2 3 3 3 2
2 6
1 3
3 5
1 6
*/
