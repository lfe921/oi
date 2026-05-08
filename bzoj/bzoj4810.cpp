#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline int read(){int x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define maxn 200005
using namespace std;
fastread
int n,m,ans[maxn],kuai,a[maxn],b[maxn],c,cnt[maxn*4];
bitset<100011> f,g,h;
struct ask {
	int l,r,ink,id,x,type;//ink:ÔÚÄÄ¸ö¿éÖĞ  
} q[maxn];
bool cmp(ask A,ask B) {
	return A.ink==B.ink?A.r<B.r:A.ink<B.ink;
}
void add(int x) {
	cnt[a[x]]++;
	if(cnt[a[x]]==1) {
		f[a[x]]=1;
		g[b[x]]=1;
	}
}
void del(int x) {
	cnt[a[x]]--;
	if(cnt[a[x]]==0) {
		f[a[x]]=0;
		g[b[x]]=0;
	}
}
bool query(ask tmp) {
	int now;
	if(tmp.type==1){ //a[i]-a[j]=x
		h=f;
		h>>=tmp.x;
		h&=f;
		if(h.count()) return 1;
	}
	else if(tmp.type==2) { //a[i]+a[j]=x
		h=g;
		h>>=(c-tmp.x);
		h&=f;
		if(h.count()) return 1;
	}
	else if(tmp.type==3) { //a[i]*a[j]=x
		now=sqrt(tmp.x+1);
		for(int i=1; i<=now; i++) {
			if(tmp.x%i==0) {
				if(cnt[i]>0&&cnt[tmp.x/i]>0)
					return 1;
			}
		}
	}
	return 0;
}
int main() {
	rd(n),rd(m);
	kuai=2*sqrt(m);
	c=100002;
	rep(i,1,n)rd(a[i]),b[i]=c-a[i];
	rep(i,1,m) {
		rd(q[i].type),rd(q[i].l);
		rd(q[i].r),rd(q[i].x);
		q[i].id=i,q[i].ink=(q[i].l-1)/kuai+1;
	}
	sort(q+1,q+m+1,cmp);
	int l=q[1].l,r=q[1].r;
	rep(i,l,r)add(i);
	ans[q[1].id]=query(q[1]);
	rep(i,2,m) {
		while(l<q[i].l) del(l++);
		while(l>q[i].l) add(--l);
		while(r<q[i].r) add(++r);
		while(r>q[i].r) del(r--);
		ans[q[i].id]=query(q[i]);
	}
	rep(i,1,m) ans[i]?puts("yuno"):puts("yumi");
	return 0;
}
