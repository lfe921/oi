#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define MAX(a,b) a=max(a,b)
#define _ 3005
using namespace std;
inline int read(){
	int x=0,fu=0;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())(fu|=(ch=='-'));
	for(;ch>='0'&&ch<='9';ch=getchar())x=x*10+ch-'0';
	return fu?-x:x;
}
char dna1[_],dna2[_];
int n,m,A,B,f[_][_][2][2],d[5][5];
int zh(char s){
	switch(s){
		case 'A':return 1;break;	case 'T':return 2;break;
		case 'G':return 3;break;	case 'C':return 4;break;
	}	return 0;
}
int main(){
	scanf("%s%s", dna1+1, dna2+1);
	n=strlen(dna1+1),m=strlen(dna2+1);
	rep(i,1,4)rep(j,1,4)d[i][j]=read();
	A=-read(),B=-read();rep(i,0,n)rep(j,0,m)
		f[i][j][1][1]=f[i][j][0][1]=f[i][j][1][0]=-1000000000;
	f[0][0][1][1]=0,f[1][0][1][0]=f[0][1][0][1]=A;
	for(int i=1,x=zh(dna1[i]);i<=n;i++,x=zh(dna1[i])){
		for(int j=1,y=zh(dna2[j]);j<=m;j++,y=zh(dna2[j])){
			rep(p,0,1)rep(q,0,1)if(p||q){
				MAX(f[i][j][1][1],f[i-1][j-1][p][q]+d[x][y]);
				MAX(f[i][j][1][0],f[i-1][j][p][q]+(q?A:B));
				MAX(f[i][j][0][1],f[i][j-1][p][q]+(p?A:B));
			}
		}
	}
	printf("%d\n", max(f[n][m][1][1],max(f[n][m][1][0],f[n][m][0][1])));
	return 0;
}
/*
ATGG
ATCC
5 -4 -4 -4
-4 5 -4 -4
-4 -4 5 -4
-4 -4 -4 5
2 1
*/
