#include <bits/stdc++.h>
using namespace std;
inline int read() {
	int x=0,f=1;  char ch=0;
	while(ch<'0'||ch>'9') {if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {(x*=10)+=ch-'0';ch=getchar();}
	return x*f;
}
int n,m,a[30],b[30],f[30][200];//前i个选了j篇 
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++)
		a[i]=read(),b[i]=read();
	memset(f,0x3f,sizeof(f));
	for(int i=1;i<=m;i++)f[i][0]=0;
	for(int j=1;j<=n;j++){
		for(int i=1;i<=m;i++){
			for(int k=0;k<=j;k++){
				f[i][j]=min(f[i][j],(int)(f[i-1][j-k]+a[i]*pow(k,b[i])));
				//cout<<f[i][j]<<" "<<(f[i-1][j-k]+a[i]*pow(k,b[i]))<<endl;
			}
		}
	}
	printf("%d\n", f[m][n]);
	return 0;
}
