#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){
	ll x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
ll siz=3;
ll n,k,mod;
struct juzhen{
	ll a[4][4];
	juzhen() {memset(a,0,sizeof(a));}
}mat,zy1,zy2;
juzhen operator * (juzhen A,juzhen B){
	juzhen ret;for(ll i=1;i<=siz;i++)
		for(ll j=1;j<=siz;j++)for(ll k=1;k<=siz;k++)
			(ret.a[i][j]+=A.a[i][k]*B.a[k][j])%=mod;
	return ret;
}
juzhen operator ^ (juzhen A,ll y){
	juzhen ret;for(ll i=1;i<=siz;i++)ret.a[i][i]=1;
	for(;y;y>>=1,A=A*A)if(y&1)ret=ret*A;return ret;
}
ll f[6000005],vis[6000005],inv[1000005];
ll exgcd(ll a,ll b,ll &x, ll &y){
	if(b==0){x=1,y=0;return a;}
	ll t=exgcd(b,a%b,y,x);
	y-=a/b*x;return t;
}
bool ck[1000005],flag;
ll circle[1000005];//Ñ­»·³¤¶È. 
juzhen ret[1000005];
ll main(){
	n=read(),k=read(),mod=read(),f[1]=f[2]=1;
	for(ll i=3;;i++){
		f[i]=(f[i-1]+f[i-2])%k;
		if(!vis[f[i]])vis[f[i]]=i;
		if(f[i]==1&&f[i-1]==1)break;
	}
	mat.a[1][1]=mat.a[1][3]=1;
	zy1.a[1][2]=zy1.a[2][1]=zy1.a[2][2]=zy1.a[3][3]=1;
	zy2.a[1][1]=zy2.a[2][2]=zy2.a[3][3]=1,zy2.a[3][2]=-1;
	for(ll tmp=1;n;){
		if(!inv[tmp]){
			ll x,y,gcd=exgcd(tmp,k,x,y);
			if(gcd!=1)inv[tmp]=-1;
			else inv[tmp]=(x+k)%k;
		}
		if(inv[tmp]==-1){mat=mat*(zy1^n);break;}
		if(!ck[tmp]||flag){
			ck[tmp]=1;
			if(!vis[inv[tmp]]){
				mat=mat*(zy1^n);break;
			}
			circle[tmp]=vis[inv[tmp]];
			if(n>=circle[tmp]){
				n-=circle[tmp];
				ret[tmp]=(zy1^circle[tmp])*zy2;
				mat=mat*ret[tmp];
				tmp=tmp*f[circle[tmp]-1]%k;
			}
			else mat=mat*(zy1^n),n=0;
		}
		else {
			juzhen temp=juzhen();ll len=0;
			temp.a[1][1]=temp.a[2][2]=temp.a[3][3]=1;
			for(ll i=tmp*f[circle[tmp]-1]%k;i!=tmp;i=i*f[circle[i]-1]%k)
				temp=temp*ret[i],len+=circle[i];
			temp=ret[tmp]*temp,len+=circle[tmp];
			mat=mat*(temp^(n/len)),n%=len,flag=1;
		}
	}
	printf("%lld\n", (mat.a[1][2]%mod+mod)%mod);
	return 0;
}
