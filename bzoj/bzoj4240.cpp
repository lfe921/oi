#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
struct node{
	int h,id;
	inline bool operator < (const node &B) const {return h>B.h;}
}a[300005];
int n,c[300005],r,lst,Add;ll ans;
void add(int x,int v){for(;x<=n;x+=(x&-x))c[x]+=v;}
int ask(int x){for(r=0;x;x-=(x&-x))r+=c[x];return r;}
int main(){
	n=read();
	for(int i=1;i<=n;i++)
		a[i].h=read(),a[i].id=i;
	sort(a+1,a+1+n);lst=1;
	for(int i=1;i<=n;i++){
		if(a[i].h!=a[i-1].h)
			for(;lst<i;lst++)add(a[lst].id,1);
		Add=ask(a[i].id);ans+=min(Add,lst-1-Add);
	}
	printf("%lld\n", ans);
	return 0;
}
