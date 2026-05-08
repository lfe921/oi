#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,k;
struct node{
	int x,r,q;
	inline bool operator < (const node &B) const {return r>B.r;}//非常关键，这样才能避免一次交谈被算两次 
}a[100005];
int lsh[100005],lxs;
#define lB(x) lower_bound(num.begin(),num.end(),x)-num.begin()
#define uB(x) upper_bound(num.begin(),num.end(),x)-num.begin()
struct bit{
	vector<int> c,num;int top,R;
	void reset(){
		sort(num.begin(),num.end());
		num.end()=unique(num.begin(),num.end());
		top=num.size(),c.resize(top+1);
	}
	void Add(int x,int v){for(;x<=top;x+=x&-x)c[x]+=v;}
	int Ask(int x){for(R=0;x;x-=x&-x)R+=c[x];return R;}
	void add(int x,int v){x=lB(x)+1;Add(x,v);}
	int ask(int l,int r){return Ask(uB(r))-Ask(lB(l));}
};
vector<bit> c;
long long ans;
int LB(int x){
	int po=lower_bound(lsh+1,lsh+1+lxs,x)-lsh;
	return (po<=lxs&&lsh[po]==x)?po-1:lxs;
}
int main(){
	n=read(),k=read();
	for(int i=1;i<=n;i++){
		a[i].x=read(),a[i].r=read();
		a[i].q=read(),lsh[i]=a[i].q;
	}
	sort(lsh+1,lsh+1+n);
	lxs=unique(lsh+1,lsh+1+n)-lsh-1;
	sort(a+1,a+1+n);c.resize(lxs);
	for(int i=1;i<=n;i++)
		c[LB(a[i].q)].num.push_back(a[i].x);
	for(int i=0;i<lxs;i++)c[i].reset();
	for(int i=1,l=1,r=1;i<=n;i++){
		for(int j=a[i].q-k,Up=a[i].q+k,p;j<=Up;j++){
			p=LB(j);if(p<lxs)ans+=c[p].ask(a[i].x-a[i].r,a[i].x+a[i].r);
		}
		c[LB(a[i].q)].add(a[i].x,1);
	}
	printf("%lld\n", ans);
	return 0;
}
