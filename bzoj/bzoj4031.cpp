#include<bits/stdc++.h>
#define ll long long
#define _ 105
#define mod 1000000000
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return x*f;
}
int n,m,tot,pos[4][2]={{0,1},{0,-1},{1,0},{-1,0}};
ll a[105][105],p[105][105];char ss[105];
int solve(int x){
	for(int i=1;i<=x;i++)for(int j=1;j<=x;j++)
		(a[i][j]+=mod)%=mod;
	ll ans=1,f=1;
	for(int i=1;i<=x;i++){
		for(int j=i+1;j<=x;j++){
			ll p=a[i][i],q=a[j][i],tmp;
			while(q){
				tmp=p/q,p%=q,p^=q^=p^=q;
				for(int i1=i;i1<=x;i1++)
					a[i][i1]=(a[i][i1]-tmp*a[j][i1]%mod+mod)%mod;
				for(int i1=i;i1<=x;i1++)a[i][i1]^=a[j][i1]^=a[i][i1]^=a[j][i1];
				f=-f;
			}
		}
		if(!a[i][i])return 0;
		(ans*=a[i][i])%=mod;
	}
	if(f==-1)return (mod-ans)%mod;return ans;
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++){
		scanf("%s", ss+1);
		for(int j=1;j<=m;j++)if(ss[j]=='.')p[i][j]=++tot;
	}
	for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
		if(p[i][j])for(int step=0;step<4;step++){
			int nxtx=i+pos[step][0],nxty=j+pos[step][1];
			if(nxtx<1||nxtx>n||nxty<1||nxty>m||!p[nxtx][nxty])continue;
			a[p[i][j]][p[i][j]]++,a[p[i][j]][p[nxtx][nxty]]--; 
		}
	}
	return printf("%d\n", solve(tot-1)),0;
}
/*
3 3
...
...
.*.
*/
