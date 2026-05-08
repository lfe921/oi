#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	#define get getchar
	//inline char get(){
	//	static char C[10000000],*l=C,*r=C;
	//	return l==r&&(r=(l=C)+fread(C,1,10000000,stdin),l==r)?EOF:*l++;
	//}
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
}
using namespace Super;
#define db double
const db E=exp(1);
int n,m,f[100005],Taylor=12;
db a[100005],b[100005];
struct LCT{
	struct lct{
		int ch[2],fa,rev;
		db s[15];
	}t[100005];
	bool isroot(int x){return t[t[x].fa].ch[0]!=x&&t[t[x].fa].ch[1]!=x;}
	void update(int x){
		if(f[x]==1){
			t[x].s[0]=sin(a[x]*0.50+b[x]);db MUL=-a[x]*a[x];
			t[x].s[1]=cos(a[x]*0.50+b[x])*a[x];
			for(int i=2;i<Taylor;i++)t[x].s[i]=t[x].s[i-2]*MUL;
		}
		else if(f[x]==2){
			t[x].s[0]=pow(E,a[x]*0.50+b[x]);
			for(int i=1;i<Taylor;i++)t[x].s[i]=t[x].s[i-1]*a[x];
		}
		else {
			t[x].s[0]=a[x]*0.50+b[x],t[x].s[1]=a[x];
			for(int i=2;i<Taylor;i++)t[x].s[i]=0;
		}
		for(int i=0;i<Taylor;i++)
			t[x].s[i]+=t[t[x].ch[0]].s[i]+t[t[x].ch[1]].s[i];
	}
	void pushdown(int x){
		if(!t[x].rev)return;t[x].rev=0;
		swap(t[x].ch[0],t[x].ch[1]);
		t[t[x].ch[0]].rev^=1,t[t[x].ch[1]].rev^=1;
	}
	int stk[100005];
	void Pushdown(int x){
		int top=1;stk[1]=x;
		for(int i=x;!isroot(i);i=t[i].fa)stk[++top]=t[i].fa;
		for(;top;top--)pushdown(stk[top]);
	}
	void rotate(int x){
		int y=t[x].fa,z=t[y].fa;bool f=t[y].ch[0]!=x;
		if(!isroot(y))t[z].ch[t[z].ch[0]!=y]=x;
		t[x].fa=z,t[y].ch[f]=t[x].ch[!f];
		t[t[x].ch[!f]].fa=y,t[x].ch[!f]=y,t[y].fa=x;
		update(y),update(x);
	}
	void splay(int x){
		for(Pushdown(x);!isroot(x);rotate(x)){
			int y=t[x].fa,z=t[y].fa;if(!isroot(y))
				((t[y].ch[0]==x)^(t[z].ch[0]==y))?rotate(x):rotate(y);
		}
	}
	void access(int x){for(int y=0;x;y=x,x=t[x].fa)splay(x),t[x].ch[1]=y,update(x);}
	void makeroot(int x){access(x),splay(x),t[x].rev^=1;}
	void split(int x,int y){makeroot(x),access(y),splay(y);}
	void link(int x,int y){makeroot(x),t[x].fa=y;}
	void cut(int x,int y){split(x,y),t[x].fa=t[y].ch[0]=0,update(y);}
	int findroot(int x){access(x),splay(x);for(;t[x].ch[0];x=t[x].ch[0]);return x;}
}lct;
signed main(){
	char S[10];int u,v;db tmp;read(n),read(m),read(u);
	for(int i=1;i<=n;i++)
		read(f[i]),scanf("%lf%lf", &a[i], &b[i]);
	for(int cas=1;cas<=m;cas++){
		scanf("%s", S);
		if(S[0]=='a'){
			read(u),u++,read(v),v++,lct.link(u,v);
		}
		else if(S[0]=='d'){
			read(u),u++,read(v),v++,lct.cut(u,v);
		}
		else if(S[0]=='m'){
			read(u),u++,lct.makeroot(u),read(f[u]);
			scanf("%lf%lf", &a[u], &b[u]),lct.update(u);
		}
		else {
			read(u),u++,read(v),v++,scanf("%lf", &tmp);
			if(lct.findroot(u)==lct.findroot(v)){
				lct.split(u,v);double ans=0,Pow=1,Fac=1;
				for(int i=0;i<Taylor;i++,Fac*=i)
					ans+=lct.t[v].s[i]*Pow/Fac,Pow*=(tmp-0.50);
				printf("%.8e\n", ans);
			}
			else puts("unreachable");
		}
	}
	return 0;
}
