#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define Max(a,b) a=max(a,b)
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define dep(i,a,b) for(int i=a;i>=b;i--)
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;
	for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int cur[201],tot[201][201],a[201][201],b[201][201];
int sum1[201][201],sum2[201][201],dp[201][201][2];
int n,m,k;
int main() {
	n=read(),m=read(),k=read();
	dep(i,n,1)rep(i,1,m) {
		a[i][j]=read();
		char cmd=getchar();
		while (cmd<'A' || cmd>'Z')cmd=getchar();
		if (cmd=='Y')b[i][j]=1;
	}
	int ans=0;
	rep(j,1,m) {
		rep(i,1,n) {
			if (!b[i][j]) {
				cur[j]=i;
				break;
			}
			ans+=a[i][j];
		}
	}
	rep(j,1,m)rep(i,cur[j],n)
		sum2[j][i]=sum1[j][i]=sum1[j][i-1]+a[i][j];
	rep(j,1,m) {
		tot[j][cur[j]]=1;
		rep(i,cur[j],n) {
			int idx=i;
			while (b[idx+1][j])idx++;
			sum2[j][i]+=sum1[j][idx]-sum1[j][i];
			tot[j][idx+1]=tot[j][i]+1;
			i=idx;
		}
	}
	rep(j,0,m)dp[j][0][0]=-I201F;
	rep(j,1,m)rep(tk,1,k) {
		dp[j][tk][0]=dp[j-1][tk][0];
		dp[j][tk][1]=dp[j-1][tk][1];
		rep(i,cur[j],n) if(!b[i][j] && tk>=tot[j][i]) {
			Max(dp[j][tk][0],dp[j-1][tk-tot[j][i]][1]+sum1[j][i]);
			Max(dp[j][tk][0],dp[j-1][tk-tot[j][i]][0]+sum2[j][i]);
			Max(dp[j][tk][1],dp[j-1][tk-tot[j][i]][1]+sum2[j][i]);
		}
	}
	printf("%d",dp[m][k][0]+ans);
	return 0;
}
