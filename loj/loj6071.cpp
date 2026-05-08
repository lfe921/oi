#include<bits/stdc++.h>
namespace Super{
	using namespace std;
	#define ll long long
	#define debug(...) fprintf(stderr, __VA_ARGS__)
	#define get getchar
//	inline char get(){
//		static char C[10000000],*l=C,*r=C;
//		return l==r&&(r=(l=C)+fread(C,1,10000000,stdin),l==r)?EOF:*l++;
//	}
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
	#define mod 1000000007
	#define inf 0x3f3f3f3f
	ll Q_P(ll x,int y){
		ll R=1;for(;y;y>>=1,x=x*x%mod)if(y&1)R=R*x%mod;return R;
	}
	ll Mul(ll x,ll y){return x*y%mod;}
	template<typename Ty> inline void Inc(Ty &x,Ty y){x+=y;x=x<mod?x:x-mod;}
	template<typename Ty> inline void Dec(Ty &x,Ty y){x-=y;x=x<0?x+mod:x;}
	template<typename Ty> inline void updmax(Ty &x,Ty y){x=x>y?x:y;}
	template<typename Ty> inline void updmin(Ty &x,Ty y){x=x<y?x:y;}
	template<typename Ty> inline int Max(Ty x,Ty y){return x>y?x:y;}
	template<typename Ty> inline int Min(Ty x,Ty y){return x<y?x:y;}
	template<typename Ty> inline bool chkmax(Ty &x,Ty y){return x<y?x=y,1:0;}
	template<typename Ty> inline bool chkmin(Ty &x,Ty y){return x>y?x=y,1:0;}
}
using namespace Super;
int n;
char s[1000005];
struct sam{
	int tot,last;
	int fa[2000005],ch[2000005][26],mx[2000005];
	sam() {last=tot=1;}
	void extend(int x){
		int p=last,np=last=++tot;mx[np]=mx[p]+1;
		for(;!ch[p][x];p=fa[p])ch[p][x]=np;
		if(!p){fa[np]=1;return;}
		int q=ch[p][x];
		if(mx[q]==mx[p]+1)fa[np]=q;
		else {
			int nq=++tot;mx[nq]=mx[p]+1;
			fa[nq]=fa[q],fa[q]=fa[np]=nq;
			memcpy(ch[nq],ch[q],sizeof(ch[q]));
			for(;ch[p][x]==q;p=fa[p])ch[p][x]=nq;
		}
	}
	int q[2000005],cnt[1000005];
	void TopoSort(int len){
		for(int i=1;i<=len;i++)cnt[i]=0;
		for(int i=2;i<=tot;i++)cnt[mx[i]]++;
		for(int i=1;i<=len;i++)cnt[i]+=cnt[i-1];
		for(int i=tot;i>1;i--)q[cnt[mx[i]]--]=i;
	}
}sam;
int f[26],g[2000005],ans=1;
int main(){
	read(n);
	for(int i=1,l;i<=n;i++){
		scanf("%s", s+1),l=strlen(s+1);
		for(int i=l;i>=1;i--)sam.extend(s[i]-'a');
		sam.TopoSort(l);
		for(int i=sam.tot-1;i>=1;i--){
			g[sam.q[i]]=1;
			for(int j=0;j<26;j++){
				if(!sam.ch[sam.q[i]][j])Inc(g[sam.q[i]],f[j]);
				else Inc(g[sam.q[i]],g[sam.ch[sam.q[i]][j]]);
			}
		}
		for(int i=0;i<26;i++)if(sam.ch[1][i])f[i]=g[sam.ch[1][i]];
		for(int i=1;i<=sam.tot;i++){
			sam.fa[i]=sam.mx[i]=0;
			for(int j=0;j<26;j++)sam.ch[i][j]=0;
		}
		sam.last=sam.tot=1;
	}
	for(int i=0;i<26;i++)Inc(ans,f[i]);
	printf("%d\n", ans);
	return 0;
}
