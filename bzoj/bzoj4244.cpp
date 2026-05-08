#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,t,u,v,d,e;
ll f[3005][3005];
int main(){
//	freopen("data.in","r",stdin);
	n=read(),t=read();
	memset(f,0x3f,sizeof(f));
	f[0][0]=0;
	for(int i=1;i<=n;i++){
		u=read(),v=read(),d=read(),e=read();
		for(int j=1;j<=n;j++)
			f[i-1][j]+=2LL*j*t;
		for(int j=0;j<=n;j++){
			f[i][j]=f[i-1][j]+u+v;
			if(j)f[i][j]=min(f[i][j],min(min(f[i-1][j-1]+v+d,f[i][j-1]+v+d),f[i-1][j]+d+e));
			if(j<n)f[i][j]=min(f[i][j],f[i-1][j+1]+u+e);
		}
		for(int j=n-1;j>=0;j--)f[i][j]=min(f[i][j],f[i][j+1]+u+e);
	}
	printf("%lld\n", f[n][0]+t*(n+1));
	return 0;
}
