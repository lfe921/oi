#include<bits/stdc++.h>
#define foor(A,B,C) for(int A = B;A<=C;A++)
using namespace std;
void read(int &x) {
int f=1;  x=0;  char s=getchar();
while(s<'0'||s>'9') {if(s=='-')f=-1;s=getchar();}
while(s>='0'&&s<='9') {x=x*10+s-'0';s=getchar();}
x*=f;}
void print(int x) {
if(x<0) {putchar('-');x=-x;}
if(x>9)print(x/10);
putchar(x%10+'0');}
int m,n,e[51][51],f[51][51][51][51];
int main(){
	read(m),read(n);foor(i,1,m)foor(j,1,n)read(e[i][j]);foor(a,1,m)foor(b,1,n)foor(c,1,m)foor(d,1,n)if(a!=c||b!=d)
	f[a][b][c][d]=e[a][b]+e[c][d]+max(max(f[a-1][b][c-1][d],f[a][b-1][c][d-1]),max(f[a-1][b][c][d-1],f[a][b-1][c-1][d]));
	print(f[m][n-1][m-1][n]);return 0;
}
