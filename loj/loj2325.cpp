#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void add(int &x,const int &y) {x+=y;x=x<mod?x:x-mod;}
int Q_P(int x,int y){int R=1;for(;y;y>>=1,x=1LL*x*x%mod)if(y&1)R=1LL*R*x%mod;return R;}
struct Matrix{
	int a[180][180],n,m;
	Matrix(const int &N=0,const int &M=0):n(N),m(M) {memset(a,0,sizeof(a));}
	inline Matrix operator * (const Matrix &B) const {
		Matrix ret=Matrix(n,B.m);for(int i=1;i<=n;i++)
			for(int k=1;k<=m;k++)if(a[i][k])for(int j=1;j<=B.m;j++)
				add(ret.a[i][j],1LL*a[i][k]*B.a[k][j]%mod);return ret;
	}
	inline Matrix operator ^ (const ll &B) const {
		Matrix ret=Matrix(n,n),x=*this;
		for(int i=1;i<=n;i++)ret.a[i][i]=1;
		for(ll y=B;y;y>>=1,x=x*x)if(y&1)ret=ret*x;
		return ret;
	}
}modify[60];
int T,m,k,tot;ll n;
struct node{
	int cnt[4];
	inline bool operator < (const node &B) const {
		return cnt[1]==B.cnt[1]?cnt[2]==B.cnt[2]?cnt[3]<B.cnt[3]:cnt[2]<B.cnt[2]:cnt[1]<B.cnt[1];
	}
}id[180],now;
#include<map>
map<node,int> mp;
void dfs(int bleed,int num){
	if(bleed>m){if(!mp[now])mp[now]=++tot,id[tot]=now;}
	else for(int i=0;i<=k;i++)if(num+i<=k)
		now.cnt[bleed]=i,dfs(bleed+1,num+i),now.cnt[bleed]=0;
}
int main(){
	T=read(),m=read(),k=read(),dfs(1,0);
	modify[0].n=modify[0].m=tot+1,modify[0].a[tot+1][tot+1]=1;
	for(int i=1;i<=tot;i++){
		now=id[i];ll sum=1;
		for(int j=1;j<=m;j++)sum+=now.cnt[j];
		int Inv=Q_P(sum,mod-2);
		modify[0].a[i][i]=Inv,modify[0].a[i][tot+1]=Inv;
		for(int j=1;j<=m;j++)if(now.cnt[j]){
			int X=now.cnt[j];now.cnt[j]--;
			if(j>1)now.cnt[j-1]++,now.cnt[m]+=(sum<k+1);
			add(modify[0].a[i][mp[now]],1LL*X*Inv%mod);
			now.cnt[j]++;
			if(j>1)now.cnt[j-1]--,now.cnt[m]-=(sum<k+1);
		}
	}
	for(int i=1;i<60;i++)modify[i]=modify[i-1]*modify[i-1];
	for(n=read();T--;T==0?0:n=read()){
		Matrix tmp=Matrix(1,tot+1);tmp.a[1][2]=1;
		for(int i=0;i<60;i++)
			if(n&(1LL<<i))tmp=tmp*modify[i];
		printf("%d\n", tmp.a[1][tot+1]);
	} 
	return 0;
}
