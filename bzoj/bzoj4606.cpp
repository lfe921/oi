#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
inline ll read() {
	ll x=0,fu=0;char ch=getchar();
	for(; ch<48||ch>57; ch=getchar())fu|=(ch=='-');
	for(; ch>47&&ch<58; ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
int n,K,a[50004];
ll R,f[50004][4][15],tmp;
char ss[50004];
int main(){
	n=read(),K=read()-1,R=read();
	scanf("%s", ss+1);
	for(int i=1;i<=n;i++){
		if(ss[i]=='A')a[i]=0;else
		if(ss[i]=='C')a[i]=1;else
		if(ss[i]=='G')a[i]=2;else
		if(ss[i]=='T')a[i]=3;else
		a[i]=4;
	}
	f[n+1][3][0]=1;
	for(int i=n;i;i--){
		if(a[i]==4){
			for(int j=0;j<4;j++)
				for(int k=0;k<=K;k++){
					if(k)for(int p=0;p<j;p++)
						f[i][j][k]+=f[i+1][p][k-1];
					for(int p=j;p<4;p++)
						f[i][j][k]+=f[i+1][p][k];
				}
		}
		else {
			for(int k=0;k<=K;k++){
				if(k)for(int p=0;p<a[i];p++)
					f[i][a[i]][k]+=f[i+1][p][k-1];
				for(int p=a[i];p<4;p++)
					f[i][a[i]][k]+=f[i+1][p][k];
			}
		}
	}
//	for(int i=1;i<=n;i++,cout<<endl)for(int j=0;j<4;j++)
//		for(int k=0;k<=K;k++)cout<<f[i][j][k]<<" ";
	for(int i=1;i<=n;i++)for(int j=0;j<4;j++)
		for(int k=1;k<=K;k++)f[i][j][k]+=f[i][j][k-1];
	for(int i=1,j;i<=n;i++){
		for(j=0;j<4;j++){
			tmp=a[i-1]>j?f[i][j][K-1]:f[i][j][K];
			if(R>tmp)R-=tmp;else break;
		}
		a[i]=j;K-=(a[i-1]>a[i]);
		if(a[i]==0)putchar('A');else
		if(a[i]==1)putchar('C');else
		if(a[i]==2)putchar('G');else
		putchar('T');
	}
	return 0;
}
/*
9 3 5
ACANNCNNG
*/
