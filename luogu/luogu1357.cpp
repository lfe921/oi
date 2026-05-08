#include<bits/stdc++.h>
#define ll long long
#define idg isdigit
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
#define rd1 inline ll read(){ll x=0,f=1;char ch=getchar();
#define rd2 for(;!idg(ch);ch=getchar())if(ch=='-')f=-1;
#define rd3 for(;idg(ch);ch=getchar())x=x*10+ch-'0';return x*f;}
#define fastread rd1 rd2 rd3
#define rd(x) x=read()
#define fin(x) freopen(x".in","r",stdin)
#define fout(x) freopen(x".out","w",stdout)
#define mod 1000000007
using namespace std;
fastread
ll n,m,k,final,tot,mx;	bool ck[70];
int dp[70],qingkuang[70],ans[70][70],zhuan[70][70];
void cheng(int a[70][70],int b[70][70]){
	int ret[70][70]={0};
	rep(i,1,tot)rep(j,1,tot)rep(p,1,tot)
		ret[i][j]=(1ll*ret[i][j]+(1ll*a[i][p]*b[p][j])%mod)%mod;
	memcpy(a,ret,sizeof(ret));
}
void get_qingkuang(){
	rep(i,0,mx){
		int tmp=i,sum=0;
		rep(j,1,m){
			if(tmp&1)sum++;
			tmp>>=1;
		}
		if(sum<=k)qingkuang[++tot]=i;
	}
}
void go(int i,int j,int tx,int ty){
	rep(p,0,m-2)
		if(((tx>>p)&1)!=((ty>>(p+1))&1))return;
	zhuan[i][j]=1;
}
void get_zhuan(){
	rep(i,1,tot)rep(j,1,tot){
		int tx=qingkuang[i],ty=qingkuang[j];
		go(i,j,tx,ty);
	}
}
void init(){
	get_qingkuang();
	rep(i,1,tot)ans[i][i]=1;
	get_zhuan();
}
void quick_pow(ll x){
	while(x){
		if(x&1ll)cheng(ans,zhuan);
		cheng(zhuan,zhuan),x>>=1ll;
	//	cout<<endl;
	//	rep(i,1,tot)cout<<ans[i][i]<<" ";cout<<endl;
	//	cout<<endl;
	}
}
int main(){
	rd(n),rd(m),rd(k),mx=(1<<m)-1;
	init();
//	cout<<endl;
//	rep(i,1,tot){rep(j,1,tot)cout<<zhuan[i][j]<<" ";cout<<endl;}cout<<endl; 
//	cout<<endl;
	quick_pow(n);
	rep(i,1,tot)final=(final*1ll+ans[i][i]*1ll)%mod;
	printf("%lld\n", final);
	return 0;
}
/*80 ·Ö Âã DP 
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
#define mod 1000000007
using namespace std;
fastread
ll n,m,k,dp[100005][40],ans,tot,mx,fangan[40];
bool ck[40],zhuan[40][40];
void get_fangan(){
	rep(i,0,mx){
		int tmp=i,sum=0;
		rep(j,1,m){
			if(tmp&1)sum++;
			tmp>>=1;
		}
		if(sum<=k)fangan[++tot]=i;
	}
}
void go(int i,int j,int tx,int ty){
	rep(p,0,m-2)
		if(((tx>>p)&1)!=((ty>>(p+1))&1))return;
	zhuan[i][j]=1;
}
void get_zhuanyi(){
	rep(i,1,tot)rep(j,1,tot){
		int tx=fangan[i],ty=fangan[j];
		go(i,j,tx,ty);
	}
}
void DP(){
	rep(i,1,tot){
		memset(dp,0,sizeof(dp));
		dp[m][i]=1;
		rep(j,m+1,m+n)rep(p,1,tot)rep(q,1,tot)
			if(zhuan[q][p])dp[j][p]=(dp[j-1][q]+dp[j][p])%mod;
		(ans+=dp[m+n][i])%=mod;
	}
}
int main(){
//	freopen("test.txt","r",stdin);
//	fin("A");fout("A");
	rd(n),rd(m),rd(k);
	mx=(1<<m)-1;
	get_fangan();
	get_zhuanyi();
	DP();
	printf("%lld\n", ans);
	return 0;
}*/
