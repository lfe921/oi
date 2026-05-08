#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,m,a[1005][1005],f[1005][1005];
int main(){
	for(int T=read();T--;){
		n=read(),m=read();
		for(int i=1;i<=n;i++)
			for(int j=1;j<=m;j++)a[i][j]=read();
		for(int i=1;i<=n;i++)for(int j=m;j>=1;j--)
			f[i][j]=max(f[i-1][j+1]+a[i][j],max(f[i-1][j],f[i][j+1]));
		printf("%d\n", f[n][1]);
	}
	return 0;
}
