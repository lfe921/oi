#include<bits/stdc++.h>
#define mod 1000000007
using namespace std;
inline int read() {
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline int add(int x,int y){x+=y;return x<mod?x:x-mod;}
int n,m,K,f[205][205],g[205][205];char a[1005],b[205];
int main() {
	n=read(),m=read(),K=read();
	scanf("%s%s", a+1, b+1),f[0][0]=g[0][0]=1;
	for(int i=1;i<=n;i++)for(int j=m;j>=1;j--)for(int k=K;k>=1;k--){
		f[j][k]=(a[i]==b[j])?add(f[j-1][k],g[j-1][k-1]):0;
		g[j][k]=add(g[j][k],f[j][k]);
	}
	printf("%d\n", g[m][K]);
	return 0;
}
