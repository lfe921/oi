//https://blog.csdn.net/q582116859/article/details/79503426
//https://blog.csdn.net/creationaugust/article/details/51205469
//https://blog.csdn.net/clover_hxy/article/details/60330856
#include<bits/stdc++.h>
#define ll long long
#define inf 1e18;
using namespace std;
ll n;
int m;
char s[100005];
namespace jzksm{
	const int maxn=4;
	struct jz{
		ll a[maxn][maxn];
	};
	jz cheng(jz A,jz B){//Floyd
		jz C;for(int i=0;i<maxn;i++)for(int j=0;j<maxn;j++)C.a[i][j]=inf;
		for(int i=0;i<maxn;i++)for(int j=0;j<maxn;j++)
			for(int k=0;k<maxn;k++)C.a[i][j]=min(C.a[i][j],A.a[i][k]+B.a[k][j]);
		return C;
	}
	jz Q_P(jz A,ll y){
		jz C;for(int i=0;i<maxn;i++)for(int j=0;j<maxn;j++)C.a[i][j]=(i==j);
		for(;y;y>>=1,A=cheng(A,A))if(y&1)C=cheng(C,A);return C;
	}
}
struct sam{
	int tot,last;
	int ch[200005][4],fa[200005],mx[200005];
	sam() {last=tot=1;}
	void extend(int x){
		int p=last,np=last=++tot;mx[np]=mx[p]+1;
		for(;p&&!ch[p][x];p=fa[p])ch[p][x]=np;
		if(!p)fa[np]=1;
		else {
			int q=ch[p][x];
			if(mx[q]==mx[p]+1)fa[np]=q;
			else {
				int nq=++tot;mx[nq]=mx[p]+1;
				memcpy(ch[nq],ch[q],sizeof(ch[q]));
				fa[nq]=fa[q],fa[q]=fa[np]=nq;
				for(;ch[p][x]==q;p=fa[p])ch[p][x]=nq;
			}
		}
	}
}ldy;
bool vis[200005];
ll f[200005][4];
void dfs(int x){
	if(vis[x])return;vis[x]=1;
	for(int i=0;i<4;i++)if(ldy.ch[x][i])
		dfs(ldy.ch[x][i]),f[x][i]=inf;
	for(int i=0;i<4;i++){
		if(!ldy.ch[x][i])f[x][i]=1;else
		for(int j=0;j<4;j++)
			f[x][j]=min(f[x][j],f[ldy.ch[x][i]][j]+1);
	}
}
using namespace jzksm;
jz A;
bool check(ll mid){
	jz tmp=Q_P(A,mid);
//	for(int i=0;i<4;i++,cout<<endl)for(int j=0;j<4;j++)cout<<tmp.a[i][j];cout<<endl;
	ll ret=inf;
	for(int i=0;i<4;i++)
		for(int j=0;j<4;j++)
			ret=min(ret,tmp.a[i][j]);
	return ret>=n;
}
int main(){
//	freopen("test.in","r",stdin);
	scanf("%lld\n%s", &n, s+1);
	m=strlen(s+1);
	for(int i=1;i<=m;i++)
		ldy.extend(s[i]-'A');
//	for(int i=1;i<=ldy.tot;i++){
//		cout<<ldy.fa[i]<<" "<<ldy.mx[i]<<" ";
//		for(int j=0;j<4;j++)cout<<ldy.ch[i][j]<<" ";
//		cout<<endl;
//	}cout<<endl;
	dfs(1);
	for(int i=0;i<4;i++)
		for(int j=0;j<4;j++)
			A.a[i][j]=f[ldy.ch[1][i]][j];
//	for(int i=0;i<4;i++,cout<<endl)
//		for(int j=0;j<4;j++)cout<<A.a[i][j]<<" ";
	ll l=1,r=n,ans=n+1,mid=(l+r)>>1;
	for(;l<=r;mid=(l+r)>>1){
		if(check(mid))ans=min(ans,mid),r=mid-1;
		else l=mid+1;
	}
//	printf("wxh says ans is %lld\n", ans);
	if(ans==n+1)puts("0");
	else printf("%lld\n", ans);
	return 0;
}
/*
5
ABCCAD
*/
