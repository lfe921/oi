#include<bits/stdc++.h>
#define mod 19650827
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<48||ch>57;ch=getchar())fu|=(ch=='-');
	for(;ch>47&&ch<58;ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
inline void add(int &x,int y){x+=y;x-=x>=mod?mod:0;}
inline int Add(int &x,int y){x+=y;return x>=mod?x-mod:x;}
int n,a[1005],f[1005][1005][2];
int main(){
	n=read();
	for(int i=1;i<=n;i++)a[i]=read(),f[i][i][0]=1;
	for(int i=n-1;i>=1;i--)for(int j=i+1;j<=n;j++){
		if(a[i]<a[i+1])add(f[i][j][0],f[i+1][j][0]);
		if(a[j]>a[j-1])add(f[i][j][1],f[i][j-1][1]);
		if(a[i]<a[j])add(f[i][j][0],f[i+1][j][1]);
		if(a[j]>a[i])add(f[i][j][1],f[i][j-1][0]);
	}
	printf("%d\n", Add(f[1][n][0],f[1][n][1]));
	return 0;
}
