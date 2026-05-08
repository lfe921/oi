//https://blog.csdn.net/qq_39972971/article/details/80051981
#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
namespace Segment_Tree{
	struct seg_tree{
		ll kadd,kmul;
		ll badd,bmul,bAdd;
		inline void clear(){bmul=kmul=1,badd=bAdd=kadd=0;}
	}s[600005];
	int n,nl,nr,vl,vr;
	struct line{
		int l,r;ll k,b;
	}li[200005];
	void pushdown(int id){
		int lid=id<<1,rid=lid|1;
		s[lid].kadd*=s[id].kmul,s[lid].kadd+=s[id].kadd;
		s[lid].kmul*=s[id].kmul;
		s[lid].badd*=s[id].bmul,s[lid].badd+=s[id].badd;
		s[lid].bmul*=s[id].bmul;
		s[lid].bAdd*=s[id].bmul,s[lid].bAdd+=s[id].bAdd;
		s[rid].kadd*=s[id].kmul,s[rid].kadd+=s[id].kadd;
		s[rid].kmul*=s[id].kmul;
		s[rid].badd*=s[id].bmul,s[rid].badd+=s[id].badd;
		s[rid].bmul*=s[id].bmul;
		s[rid].bAdd*=s[id].bmul,s[rid].bAdd+=s[id].bAdd;
		s[id].clear();
	}
	void build(int id,int l,int r){
		s[id].clear();
		if(l==r)return;
		int mid=(l+r)>>1;
		build(id<<1,l,mid);
		build(id<<1|1,mid+1,r);
	}
	void add(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){s[id].badd+=v;return;}
		pushdown(id);int mid=(l+r)>>1;
		if(mid>=mr)add(id<<1,l,mid,ml,mr,v);else
		if(mid<ml)add(id<<1|1,mid+1,r,ml,mr,v);else
		add(id<<1,l,mid,ml,mid,v),add(id<<1|1,mid+1,r,mid+1,mr,v); 
	}
	void mul(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){
			s[id].badd*=v,s[id].bAdd*=v,s[id].bmul*=v;
			s[id].kadd*=v,s[id].kmul*=v;return;
		}
		pushdown(id);int mid=(l+r)>>1;
		if(mid>=mr)mul(id<<1,l,mid,ml,mr,v);else
		if(mid<ml)mul(id<<1|1,mid+1,r,ml,mr,v);else
		mul(id<<1,l,mid,ml,mid,v),mul(id<<1|1,mid+1,r,mid+1,mr,v);
	}
	void _add_mul(int id,int l,int r,int ml,int mr,int v){
		if(l==ml&&r==mr){s[id].bAdd+=v,s[id].kadd+=v;return;}
		pushdown(id);int mid=(l+r)>>1;
		if(mid>=mr)_add_mul(id<<1,l,mid,ml,mr,v);else
		if(mid<ml)_add_mul(id<<1|1,mid+1,r,ml,mr,v);else
		_add_mul(id<<1,l,mid,ml,mid,v),_add_mul(id<<1|1,mid+1,r,mid+1,mr,v);
	}
	void getval(int id,int l,int r,int po){
		if(l==r){
			li[po].k*=s[id].kmul,li[po].k+=s[id].kadd;
			li[po].b*=s[id].bmul,li[po].b+=s[id].badd;
			li[po].b+=s[id].bAdd*li[po].l;
			s[id].clear();return;
		}
		pushdown(id);int mid=(l+r)>>1;
		if(mid>=po)getval(id<<1,l,mid,po);
		else getval(id<<1|1,mid+1,r,po);
	}
	ll val(int po,int Po){return (Po-li[po].l)*li[po].k+li[po].b;}
	void Build(int N,int L,int R){
		n=N<<1|1,nl=nr=N+1,vl=L,vr=R;
		li[N+1]=(line){vl,vr,1,vl};
		build(1,1,n);
	}
	void add(int x){
		getval(1,1,n,nr);
		if(val(nr,li[nr].r)+x<=vr){
			add(1,1,n,nl,nr,x);return;
		}
		while(nl<=nr){
			if(val(nr,li[nr].l)+x>=vr)
				getval(1,1,n,--nr);
			else {
				int l=li[nr].l,r=li[nr].r+1;
				for(int mid=(l+r)>>1;l<r;mid=(l+r)>>1)
					val(nr,mid)+x<=vr?l=mid+1:r=mid;
				li[nr].r=l-1;
				add(1,1,n,nl,nr,x);
				getval(1,1,n,++nr);
				li[nr]=(line){l,vr,0,vr};
				return;
			}
		}
		getval(1,1,n,++nr);
		li[nr]=(line){vl,vr,0,vr};
	}
	void del(int x){
		getval(1,1,n,nl);
		if(val(nl,li[nl].l)-x>=vl){
			add(1,1,n,nl,nr,-x);return;
		}
		while(nl<=nr){
			if(val(nl,li[nl].r)-x<=vl)
				getval(1,1,n,++nl);
			else {
				int l=li[nl].l-1,r=li[nl].r;
				for(int mid=(l+r+1)>>1;l<r;mid=(l+r+1)>>1)
					val(nl,mid)-x>=vl?r=mid-1:l=mid;
				li[nl].b=val(nl,l+1);
				li[nl].l=l+1;
				add(1,1,n,nl,nr,-x);
				getval(1,1,n,--nl);
				li[nl]=(line){vl,l,0,vl};
				return;
			}
		}
		getval(1,1,n,--nl);
		li[nl]=(line){vl,vr,0,vl};
	}
	void mul(int x){
		getval(1,1,n,nr);
		if(val(nr,li[nr].r)*x<=vr){
			mul(1,1,n,nl,nr,x);return;
		}
		while(nl<=nr){
			if(val(nr,li[nr].l)*x>=vr)
				getval(1,1,n,--nr);
			else {
				int l=li[nr].l,r=li[nr].r+1;
				for(int mid=(l+r)>>1;l<r;mid=(l+r)>>1)
					val(nr,mid)*x<=vr?l=mid+1:r=mid;
				li[nr].r=l-1;
				mul(1,1,n,nl,nr,x);
				getval(1,1,n,++nr);
				li[nr]=(line){l,vr,0,vr};
				return;
			}
		}
		getval(1,1,n,++nr);
		li[nr]=(line){vl,vr,0,vr};
	}
	void _add_mul(ll x){
		getval(1,1,n,nr);
		if(val(nr,li[nr].r)+li[nr].r*x<=vr){
			_add_mul(1,1,n,nl,nr,x);return;
		}
		while(nl<=nr){
			if(val(nr,li[nr].l)+li[nr].l*x>=vr)
				getval(1,1,n,--nr);
			else {
				int l=li[nr].l,r=li[nr].r+1;
				for(int mid=(l+r)>>1;l<r;mid=(l+r)>>1)
					val(nr,mid)+mid*x<=vr?l=mid+1:r=mid;
				li[nr].r=l-1;
				_add_mul(1,1,n,nl,nr,x);
				getval(1,1,n,++nr);
				li[nr]=(line){l,vr,0,vr};
				return;
			}
		}
		getval(1,1,n,++nr);
		li[nr]=(line){vl,vr,0,vr};
	}
	ll query(int x){
		for(int l=nl,r=nr,mid=(l+r)>>1;;mid=(l+r)>>1){
			if(li[mid].l<=x&&li[mid].r>=x)return val(mid,x);
			else if(li[mid].l<=x)l=mid+1;else r=mid-1;
		}
	}
}
#define St Segment_Tree
char getChar() {
	char x=getchar();
	while(x!='+'&&x!='-'&&x!='*'&&x!='@')x = getchar();
	return x;
}
int main(){
//	freopen("data.in","r",stdin);
	int n=read(),l=read(),r=read(),x;
	St::Build(n,l,r);char s;
	for(int i=1;i<=n;i++){
		s=getChar(),x=read();
		if(s=='+')St::add(x);else if(s=='-')St::del(x);
		else if(s=='*')St::mul(x);else St::_add_mul(x);
	}
	for(int i=St::nl;i<=St::nr;i++)St::getval(1,1,St::n,i);
	for(int Q=read();Q--;)
		x=read(),printf("%lld\n", St::query(x));
	return 0;
}
