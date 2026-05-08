#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
char a[100005],b[100005];
int fac[200005],inv[200005],c00,c01,c10,c11,C00,C01,C10,C11;
int Q_P(int x,int y){int R=1;for(;y;y>>=1,x=1LL*x*x%mod)if(y&1)R=1LL*R*x%mod;return R;}
int C(int n,int m){return n<m?0:1LL*fac[n]*inv[m]%mod*inv[n-m]%mod;}
int g(int n,int m){return n==0?m==0:C(n+m-1,n-1);}
int calc(char *s){//统计小于等于s的有多少个. 
	c00=C00,c01=C01,c10=C10,c11=C11;
	int n=strlen(s+1),all=c00+c01+c10+c11+1;
	if(n>all){
		if(c10==c01)return 1LL*g(c10+1,c11)*g(c01,c00)%mod;else
		if(c10==c01+1)return 1LL*g(c10,c11)*g(c01+1,c00)%mod;else
		return 0;
	}
	else if(n<all)return 0;int ret=0;
	for(int i=2;i<=n&&~c00&&~c01&&~c10&&~c11;i++){
		if(s[i]=='1'){
			s[i-1]=='0'?c00--:c10--;
			if(c10==c01)ret=(ret+1LL*g(c10,c11)*g(c01+1,c00))%mod;else
			if(c10+1==c01)ret=(ret+1LL*g(c10+1,c11)*g(c01,c00))%mod;
			s[i-1]=='0'?c00++:c10++;
		}
		s[i-1]=='0'?s[i]=='0'?c00--:c01--:s[i]=='0'?c10--:c11--;
	}
	return ret;
}
int is(char *s){
	int n=strlen(s+1);c00=C00,c01=C01,c10=C10,c11=C11;
	for(int i=1;i<n;i++)s[i]=='0'?s[i+1]=='0'?c00--:c01--:s[i+1]=='0'?c10--:c11--;
	return c00==0&&c01==0&&c10==0&&c11==0;
}
int main(){
	scanf("%s%s", a+1, b+1),fac[0]=1;
	C00=read(),C01=read(),C10=read(),C11=read();
	for(int i=1;i<=200000;i++)fac[i]=1LL*fac[i-1]*i%mod;
	inv[200000]=Q_P(fac[200000],mod-2);
	for(int i=200000;i>=1;i--)inv[i-1]=1LL*inv[i]*i%mod;
	int ans=calc(b)-calc(a)+is(b);ans=ans<0?ans+mod:ans;
	printf("%d\n", ans<mod?ans:ans-mod);
	return 0;
}
